IS Lab Week 10 - Network Scanning & Discovery (Nmap) - FINAL SOLUTION
Student: Muhammad Hussain Raza Durrani | Date: 10 Dec 2026

WHAT IS HERE
- Week_10_Nmap_Lab_Report_FINAL.docx / .pdf : the filled final report (Task 5, 15 marks)
  with Tasks 1-4 answered from real scan output, screenshot index and security summary.
- network_map.png : Task 4 network map diagram (also embedded in the report).
- SUMMARY.txt : one-page digest of all results.
- scan_report.txt / scan_report.xml / report.html : Experiment 5 exports.
- hosts.txt : Experiment 1 saved host list.
- week10_results/ : raw output of EVERY step (command + output in each file =
  the screenshot evidence). Files named *_attempt.txt are the teacher's exact
  commands that this sandbox blocked; the paired files are the working runs.
- week10_nmap_lab_adapted.sh / week10_part2_loopback.sh : the exact scripts run.

IMPORTANT - HOW IT WAS RUN (also stated in the report's methods note)
Run on Muse's sandboxed Ubuntu 24.04 VM. The sandbox blocks raw sockets
(CAP_NET_RAW dropped), so -sS/-PE/-sU/-O/-A/-sA could not execute; each was
attempted and its error saved, then the closest working equivalent was run
(-sT -Pn --unprivileged connect scans, banner-based OS ID). Target = the lab
VM itself (127.0.0.1) with real OpenSSH/vsFTPd/Python-HTTP services started
for the lab; its external address gives false results through the sandbox's
transparent proxy (documented in the report). Nothing was scanned except
this machine and its own /30 network.
