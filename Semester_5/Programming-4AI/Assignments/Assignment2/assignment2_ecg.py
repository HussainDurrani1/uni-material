"""Assignment 2 - ECG Feature Engineering and Beat Segmentation.

Required external libraries: NumPy and SciPy ONLY.
Python standard library handles CSV, file paths, ZIP, and SCP-code parsing.

Dataset structure (PhysioNet PTB-XL v1.0.3):
    ptb-xl/
        ptbxl_database.csv
        scp_statements.csv
        records500/00000/00001_hr.hea
        records500/00000/00001_hr.dat
        ...

Outputs:
    assignment2_output/master_index.csv         (submit)
    assignment2_output/two_patients_beats.zip    (submit)
    assignment2_output/beats_all/beat1.npy ...   (generated; do NOT submit all)

Each stored beat has shape (12, 376) and dtype float32.
"""

import ast
import csv
import sys
import zipfile
from pathlib import Path

import numpy as np
from scipy.signal import butter, sosfiltfilt, find_peaks
from scipy.ndimage import uniform_filter1d

# Change this path in Spyder, or pass a dataset folder in Konsole:
# python assignment2_ecg.py /path/to/ptb-xl
DATASET_DIR = Path(__file__).resolve().parent / "ptb-xl"

FS = 500
NUM_LEADS = 12
LEFT = 125
RIGHT = 250
BEAT_LENGTH = LEFT + RIGHT + 1  # inclusive R-125 through R+250 = 376
LEAD_ORDER = ("I", "II", "III", "aVR", "aVL", "aVF",
              "V1", "V2", "V3", "V4", "V5", "V6")


def load_diagnostic_mapping(csv_path):
    """Map SCP codes to diagnostic superclass MI or NORM."""
    result = {}
    with csv_path.open(newline="", encoding="utf-8-sig") as handle:
        for row in csv.DictReader(handle):
            code = row.get("", "").strip()  # unnamed index is the SCP code
            group = row.get("diagnostic_class", "").strip().upper()
            if code and group in {"MI", "NORM"}:
                result[code] = group
    if not result:
        raise ValueError("No MI/NORM mappings found in scp_statements.csv")
    return result


def diagnosis_from_codes(scp_codes, mapping):
    """Select one unambiguous diagnostic class; reject mixed MI/NORM cases."""
    try:
        codes = ast.literal_eval(scp_codes)
    except (ValueError, SyntaxError):
        return None
    if not isinstance(codes, dict):
        return None
    labels = {mapping[code] for code in codes if code in mapping}
    return next(iter(labels)) if len(labels) == 1 else None


def selected_records(csv_path, mapping):
    """Read patient metadata using standard-library CSV, not Pandas."""
    records = []
    with csv_path.open(newline="", encoding="utf-8-sig") as handle:
        reader = csv.DictReader(handle)
        needed = {"patient_id", "filename_hr", "scp_codes"}
        if not needed.issubset(reader.fieldnames or []):
            raise ValueError("Metadata is missing required columns: " + str(needed))
        for row in reader:
            label = diagnosis_from_codes(row["scp_codes"], mapping)
            if label is None:
                continue
            patient = row["patient_id"].strip()
            relative = row["filename_hr"].strip()
            if not patient or not relative:
                continue
            # PTB-XL stores patient_id as strings such as '15709.0'.
            try:
                patient = str(int(float(patient)))
            except ValueError:
                continue
            records.append((patient, relative, label))
    return records


def read_wfdb_format16(record_base):
    """Load PTB-XL's 12-lead WFDB format-16 .hea/.dat pair without wfdb.

    WFDB 16 stores time-interleaved little-endian signed 16-bit samples.
    Each channel's physical mV is (digital - adc_zero_baseline) / adc_gain.
    Unsupported storage formats fail explicitly rather than being misread.
    """
    header_path = Path(str(record_base) + ".hea")
    with header_path.open(encoding="ascii", errors="replace") as handle:
        lines = [line.strip() for line in handle
                 if line.strip() and not line.lstrip().startswith("#")]
    main = lines[0].split()
    n_leads = int(main[1])
    frequency = int(float(main[2].split("/")[0]))
    count = int(main[3])
    if n_leads != NUM_LEADS or frequency != FS:
        raise ValueError("Expected 12 leads sampled at 500 Hz")
    if len(lines) < NUM_LEADS + 1:
        raise ValueError("WFDB header has too few channel lines")

    file_names, gains, baselines, leads = [], [], [], []
    for line in lines[1:1 + NUM_LEADS]:
        parts = line.split()
        if len(parts) < 5 or parts[1] != "16":
            raise ValueError("This reader supports only unmodified WFDB format 16")
        file_names.append(parts[0])
        # Example gain field: 1000.0(0)/mV ; baseline is parenthesized 0.
        gain_part = parts[2].split("/")[0]
        if "(" in gain_part:
            gain_str, baseline_str = gain_part.split("(", 1)
            baseline = float(baseline_str.rstrip(")"))
        else:
            gain_str = gain_part
            baseline = float(parts[4])  # WFDB adc_zero when no (baseline)
        gain = float(gain_str)
        if gain == 0:
            raise ValueError("Invalid zero ADC gain")
        gains.append(gain)
        baselines.append(baseline)
        leads.append(parts[-1])
    if len(set(file_names)) != 1:
        raise ValueError("Multiple WFDB .dat files per record are not supported")
    # WFDB headers often use AVR/AVL/AVF rather than aVR/aVL/aVF.
    # Treat capitalization consistently while preserving the required order.
    normalized_leads = [lead.upper() for lead in leads]
    normalized_order = [lead.upper() for lead in LEAD_ORDER]
    if (len(set(normalized_leads)) != NUM_LEADS or
            set(normalized_leads) != set(normalized_order)):
        raise ValueError(
            "Unexpected ECG lead names in {}: {} (expected {})".format(
                header_path, leads, list(LEAD_ORDER)))

    data_path = header_path.parent / file_names[0]
    raw = np.fromfile(data_path, dtype="<i2")
    if raw.size != count * NUM_LEADS:
        raise ValueError("Waveform size does not agree with header")
    raw = raw.reshape(count, NUM_LEADS).astype(np.float64)
    raw -= np.asarray(baselines)[None, :]
    raw /= np.asarray(gains)[None, :]
    order = [normalized_leads.index(lead) for lead in normalized_order]
    return raw[:, order]


def correct_baseline(signal):
    """Task 1: 4th-order Butterworth 0.5-Hz LP estimate, then broadcast.

    The 12-channel average is the single reference signal. Subtract its
    zero-phase low-pass baseline simultaneously from all 12 channels.
    """
    reference = signal.mean(axis=1)
    lowpass = butter(4, 0.5, btype="lowpass", fs=FS, output="sos")
    baseline = sosfiltfilt(lowpass, reference)
    return signal - baseline[:, np.newaxis]  # NumPy broadcasting


def detect_r_peaks(lead_ii):
    """Task 2: Pan-Tompkins-style QRS detection and R-peak refinement.

    5-15 Hz bandpass -> derivative -> square -> 75-point (150 ms) moving
    window integration -> locally adaptive threshold -> peaks. Integration
    peaks are localized back to the ECG's R-wave neighborhood.
    """
    bandpass = butter(3, (5.0, 15.0), btype="bandpass",
                        fs=FS, output="sos")
    filtered = sosfiltfilt(bandpass, lead_ii)
    derivative = np.gradient(filtered)
    squared = derivative ** 2
    integrated = uniform_filter1d(squared, size=75, mode="nearest")

    # Dynamic 2-second baseline and deviation estimate, calculated at every
    # sample. The threshold follows local changes in QRS amplitude.
    local_level = uniform_filter1d(integrated, size=FS * 2, mode="nearest")
    local_dev = uniform_filter1d(np.abs(integrated - local_level),
                                 size=FS * 2, mode="nearest")
    threshold = local_level + 0.45 * local_dev
    candidates, _ = find_peaks(integrated, height=threshold,
                               distance=int(0.28 * FS))

    # The integrator produces delayed broad peaks. Search +/- 120 ms around
    # each candidate for the dominant extremum of the 5-15 Hz QRS waveform.
    radius = int(0.12 * FS)
    refined = []
    for peak in candidates:
        a = max(0, peak - radius)
        b = min(len(filtered), peak + radius + 1)
        if b <= a:
            continue
        local = filtered[a:b]
        location = a + int(np.argmax(np.abs(local)))
        refined.append(location)

    # Drop duplicate detections of the same QRS complex (250-ms refractory).
    min_gap = int(0.25 * FS)
    unique = []
    for peak in sorted(set(refined)):
        if unique and peak - unique[-1] < min_gap:
            if abs(filtered[peak]) > abs(filtered[unique[-1]]):
                unique[-1] = peak
        else:
            unique.append(peak)
    return np.asarray(unique, dtype=np.int64)


def choose_sample_patients(records):
    """Prefer one MI patient and one NORM patient for the verification ZIP."""
    chosen = {}
    for patient, _name, label in records:
        if label not in chosen:
            chosen[label] = patient
        if "MI" in chosen and "NORM" in chosen:
            break
    if set(chosen) != {"MI", "NORM"} or chosen["MI"] == chosen["NORM"]:
        raise ValueError("Could not find two distinct sample patients (MI, NORM)")
    return {chosen["MI"], chosen["NORM"]}


def run(dataset_dir):
    dataset_dir = Path(dataset_dir).expanduser().resolve()
    metadata = dataset_dir / "ptbxl_database.csv"
    statements = dataset_dir / "scp_statements.csv"
    if not metadata.is_file() or not statements.is_file():
        raise FileNotFoundError(
            "Missing ptbxl_database.csv or scp_statements.csv in "
            + str(dataset_dir))
    if not (dataset_dir / "records500").is_dir():
        raise FileNotFoundError("Missing records500 folder (500 Hz ECG files)")

    mapping = load_diagnostic_mapping(statements)
    records = selected_records(metadata, mapping)
    if not records:
        raise ValueError("No unambiguous MI/NORM records found")
    sample_patients = choose_sample_patients(records)
    output = Path(__file__).resolve().parent / "assignment2_output"
    beats_dir = output / "beats_all"
    beats_dir.mkdir(parents=True, exist_ok=True)
    index_path = output / "master_index.csv"
    zip_path = output / "two_patients_beats.zip"
    # Refuse to mix results from an earlier run with new results.
    if index_path.exists() or zip_path.exists() or any(beats_dir.iterdir()):
        raise FileExistsError(
            "assignment2_output already contains results. Rename/delete that "
            "folder to start a completely new run.")

    count = 0
    processed = 0
    with index_path.open("w", newline="", encoding="utf-8") as csv_file, \
            zipfile.ZipFile(zip_path, "w", compression=zipfile.ZIP_DEFLATED,
                            compresslevel=4) as archive:
        writer = csv.writer(csv_file)
        writer.writerow(("patient_id", "file_name", "label"))

        for index, (patient, relative_name, label) in enumerate(records, 1):
            base = dataset_dir / relative_name
            if not Path(str(base) + ".hea").is_file() or \
                    not Path(str(base) + ".dat").is_file():
                raise FileNotFoundError("Missing waveform for " + relative_name)

            signal = read_wfdb_format16(base)
            cleaned = correct_baseline(signal)
            r_peaks = detect_r_peaks(cleaned[:, 1])  # Lead II is at index 1
            for r in r_peaks:
                # Required inclusive interval [R-125, R+250].
                if r < LEFT or r + RIGHT >= len(cleaned):
                    continue
                beat = cleaned[r - LEFT:r + RIGHT + 1, :].T.astype(np.float32)
                if beat.shape != (NUM_LEADS, BEAT_LENGTH):
                    raise AssertionError("Beat dimensions must be (12, 376)")
                count += 1
                name = "beat" + str(count) + ".npy"
                file_path = beats_dir / name
                np.save(file_path, beat, allow_pickle=False)
                writer.writerow((patient, name, label))
                if patient in sample_patients:
                    archive.write(file_path, arcname=name)
            processed += 1
            if index % 250 == 0 or index == len(records):
                print("Processed {}/{} records; saved {} beats".format(
                    index, len(records), count), flush=True)

    # Verify sample archive contains every beat for exactly two patients.
    sample_names = set()
    with index_path.open(newline="", encoding="utf-8") as handle:
        for row in csv.DictReader(handle):
            if row["patient_id"] in sample_patients:
                sample_names.add(row["file_name"])
    with zipfile.ZipFile(zip_path) as archive:
        if set(archive.namelist()) != sample_names:
            raise AssertionError("Sample archive and CSV entries do not match")
    if not sample_names:
        raise RuntimeError("Selected sample patients had no valid beats")
    print("\nDONE. Processed records:", processed)
    print("Total beats:", count)
    print("Sample patients:", ", ".join(sorted(sample_patients)))
    print("Submit:", index_path)
    print("Submit:", zip_path)
    print("Submit: assignment2_ecg.py")
    print("All generated .npy files remain in:", beats_dir)


if __name__ == "__main__":
    run(Path(sys.argv[1]) if len(sys.argv) > 1 else DATASET_DIR)
