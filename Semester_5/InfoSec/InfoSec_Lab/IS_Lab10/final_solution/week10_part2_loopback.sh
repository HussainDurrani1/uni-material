#!/usr/bin/env bash
# Part 2 - corrected target scans.
# Why: scanning this VM's external address (198.19.0.2) is distorted by the
# sandbox's transparent egress proxy, which ACCEPTS every TCP connection, so
# Nmap reported ~1000 ports "open" (see exp2_external_ip_proxy_artefact.txt)
# while `ss` proved only 3 services listen. The same host scanned via its
# loopback address (127.0.0.1) bypasses the proxy and gives true results.
# All scans use -Pn --unprivileged (connect mode) because CAP_NET_RAW is
# dropped in this sandbox; -sV/-sC refuse to start at all without it.
set -u
OUT="$HOME/workspace/week10-nmap-lab/week10_results"
cd "$OUT" || exit 1
mv exp2_step1_connect_scan.txt exp2_external_ip_proxy_artefact.txt 2>/dev/null
mv exp2_step2_full_tcp.txt exp2_external_ip_full_tcp_proxy_artefact.txt 2>/dev/null
TARGET="127.0.0.1"

run() { local f=$1; shift
  { echo; echo "================================================================"
    echo "[$(date '+%F %T %Z')]  \$ $*"
    echo "================================================================"; } | tee "$f"
  timeout 900 "$@" 2>&1 | tee -a "$f"; return 0; }

run exp2_step1_connect_scan.txt   nmap -sT -Pn --unprivileged "$TARGET"
run exp2_step2_full_tcp.txt       nmap -p- -sT -Pn --unprivileged "$TARGET"
run exp2_step3_version_scan.txt   nmap -sV -Pn --unprivileged "$TARGET"
run exp2_step5_script_scan.txt    nmap -sC -Pn --unprivileged "$TARGET"
run exp3_step2_aggressive_equiv.txt nmap -sV -sC -Pn --unprivileged "$TARGET"
{ echo; echo "\$ ss -tlnp   (ground truth: services actually listening on the target)"
  ss -tlnp; } > exp2_ss_ground_truth.txt 2>&1; cat exp2_ss_ground_truth.txt

# Experiment 5 exports (working equivalent of -A: -sV -sC; -A itself is in exp3_step2_aggressive_attempt.txt)
run exp5_step1_export_txt.txt    nmap -sV -sC -Pn --unprivileged "$TARGET" -oN scan_report.txt
run exp5_step2_export_xml.txt    nmap -sV -sC -Pn --unprivileged "$TARGET" -oX scan_report.xml
run exp5_step3_export_html.txt   xsltproc /usr/share/nmap/nmap.xsl scan_report.xml -o report.html
ls -l scan_report.txt scan_report.xml report.html
echo "PART2 DONE"
