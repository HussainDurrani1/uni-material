#!/usr/bin/env bash
# =============================================================================
# Lab Week 10 - Network Scanning & Discovery (Nmap) - ADAPTED runner
# Adapted from Hussain's week10_nmap_lab.sh for THIS machine (Muse's Ubuntu
# 24.04 sandbox VM). The sandbox drops CAP_NET_RAW, so raw-socket scans
# (-sS, -PE, -sU, -O, -A, -sA, ARP) fail with "Operation not permitted".
# For every such step this runner FIRST runs the teacher's exact command and
# saves its real output (the error), THEN runs the closest working equivalent
# (TCP-connect mode, --unprivileged) so the experiment still produces data.
# Network: 198.19.0.0/30 (this VM's own attached network - the only network
# this machine owns). Target: 198.19.0.2, a live host found in Experiment 1,
# running real lab services started for this lab: OpenSSH 22, vsFTPd 21,
# Python HTTP 80.
# =============================================================================
set -u
OUT="${1:-$HOME/workspace/week10-nmap-lab/week10_results}"
CIDR="198.19.0.0/30"
TARGET="198.19.0.2"
GW="198.19.0.1"
mkdir -p "$OUT" && cd "$OUT" || exit 1

run() {  # run <logfile> <command...>
  local f=$1; shift
  { echo; echo "================================================================"
    echo "[$(date '+%F %T %Z')]  \$ $*"
    echo "================================================================"; } | tee "$f"
  timeout 600 "$@" 2>&1 | tee -a "$f"
  return 0
}

echo "Scanner: $(hostname) | My IP: 198.19.0.2 (host0) | Gateway: $GW | Range: $CIDR | Target: $TARGET"

# =============================== EXPERIMENT 1 ================================
echo; echo "######## EXPERIMENT 1 - Host discovery ########"
run exp1_step1_ip_a.txt            ip a
run exp1_step2_arp_sweep_attempt.txt nmap -sn "$CIDR"
run exp1_step2_arp_sweep.txt       nmap -sn --unprivileged "$CIDR"
run exp1_step3_icmp_sweep_attempt.txt nmap -PE -sn "$CIDR"
run exp1_step3_icmp_sweep.txt      nmap -PE -sn --unprivileged "$CIDR"
run exp1_step4_tcp_ping_sweep_attempt.txt nmap -PS22,80,443 -sn "$CIDR"
run exp1_step4_tcp_ping_sweep.txt  nmap -PS22,80,443 -sn --unprivileged "$CIDR"
run exp1_step5_save_hosts.txt      nmap -sn --unprivileged "$CIDR" -oN hosts.txt
run exp1_bonus_icmp_forced_ip_attempt.txt nmap -PE -sn --send-ip "$CIDR"
run exp1_gateway_detail.txt        nmap -sT -Pn -sV -p 53,80,3128,8000 "$GW"

# =============================== EXPERIMENT 2 ================================
echo; echo "######## EXPERIMENT 2 - Port scanning (TARGET=$TARGET) ########"
run exp2_step1_syn_attempt.txt   nmap -sS "$TARGET"
run exp2_step1_connect_scan.txt  nmap -sT "$TARGET"
run exp2_step2_full_tcp.txt      nmap -p- -sT "$TARGET"
run exp2_step3_version_scan.txt  nmap -sV "$TARGET"
run exp2_step4_udp_attempt.txt   nmap -sU --top-ports 100 "$TARGET"
{ echo; echo "--- UDP evidence (nmap -sU needs raw sockets, blocked above) ---"
  echo "\$ ss -unlp   (UDP listeners on target)"; ss -unlp
  echo; echo "\$ dig @$GW google.com +short   (proves a real UDP service, DNS/53, on the other discovered host)"
  timeout 15 dig "@$GW" google.com +short
  echo; echo "\$ timeout 10 nmap -sU -p 53 $GW   (attempt on gateway)"; timeout 10 nmap -sU -p 53 "$GW" 2>&1
} > exp2_step4_udp_evidence.txt 2>&1; cat exp2_step4_udp_evidence.txt
run exp2_step5_script_scan.txt   nmap -sC "$TARGET"

# =============================== EXPERIMENT 3 ================================
echo; echo "######## EXPERIMENT 3 - OS detection & firewall ########"
run exp3_step1_os_detect_attempt.txt nmap -O "$TARGET"
{ echo; echo "--- OS evidence from service banners (target is this lab VM) ---"
  echo "\$ uname -a"; uname -a
  echo "\$ grep PRETTY /etc/os-release"; grep PRETTY_NAME /etc/os-release
  echo "SSH banner: SSH-2.0-OpenSSH_9.6p1 Ubuntu-3ubuntu13.20 (from -sV scan)"
} > exp3_step1_os_evidence.txt 2>&1; cat exp3_step1_os_evidence.txt
run exp3_step2_aggressive_attempt.txt nmap -A "$TARGET"
run exp3_step2_aggressive_equiv.txt   nmap -sV -sC "$TARGET"
run exp3_step3_ack_attempt.txt        nmap -sA "$TARGET"
run exp3_step3_firewall_evidence.txt  nmap -sT -Pn -p 22,53,80,443,3128,8000 "$GW"

# =============================== EXPERIMENT 4 ================================
echo; echo "######## EXPERIMENT 4 - Network mapping ########"
run exp4_step1_traceroute_google.txt  traceroute google.com
run exp4_step2_nmap_traceroute_attempt.txt nmap --traceroute "$TARGET"
run exp4_step2_traceroute_target.txt  traceroute -w 2 -q 1 -m 5 "$TARGET"
run exp4_step3_whois_attempt.txt      whois google.com
{ echo; echo "--- Registry data for google.com via RDAP (HTTPS equivalent of WHOIS) ---"
  timeout 20 curl -s https://rdap.verisign.com/com/v1/domain/google.com
} > exp4_step3_rdap_google.txt 2>&1
head -c 2000 exp4_step3_rdap_google.txt

# =============================== EXPERIMENT 5 ================================
echo; echo "######## EXPERIMENT 5 - Export reports ########"
run exp5_step1_export_txt.txt    nmap -sV -sC "$TARGET" -oN scan_report.txt
run exp5_step2_export_xml.txt    nmap -sV -sC "$TARGET" -oX scan_report.xml
if [ -f /usr/share/nmap/nmap.xsl ]; then
  run exp5_step3_export_html.txt xsltproc /usr/share/nmap/nmap.xsl scan_report.xml -o report.html
else
  run exp5_step3_export_html.txt xsltproc scan_report.xml -o report.html
fi
ls -l

echo; echo "DONE. Results in: $(pwd)"
