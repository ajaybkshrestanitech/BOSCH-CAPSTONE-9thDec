"""Hardware-in-the-loop smoke test: read the board's UART and expect a boot banner.

The KL25Z demo firmware prints e.g. "BOOT OK brake-ecu 1.4.0" on the OpenSDA virtual COM port (115200 baud).
Writes a JUnit XML file so Azure Pipelines shows the result in the Tests tab.

Usage: python hil/smoke_test.py --port COM5 --expect "BOOT OK" --timeout 20 --junit hil-results.xml
       (pip install pyserial)
"""
import argparse, sys, time
from xml.sax.saxutils import escape

def junit(path, ok, detail, secs):
    fail = "" if ok else f'<failure message="smoke test failed">{escape(detail)}</failure>'
    with open(path, "w", encoding="utf-8") as f:
        f.write(f'<?xml version="1.0"?><testsuite name="HIL" tests="1" failures="{0 if ok else 1}">'
                f'<testcase classname="hil.kl25z" name="boot_banner" time="{secs:.1f}">{fail}</testcase></testsuite>')

def main():
    ap = argparse.ArgumentParser()
    ap.add_argument("--port", required=True)
    ap.add_argument("--baud", type=int, default=115200)
    ap.add_argument("--expect", default="BOOT OK")
    ap.add_argument("--timeout", type=int, default=20)
    ap.add_argument("--junit", default="hil-results.xml")
    a = ap.parse_args()
    import serial
    start, seen = time.time(), []
    with serial.Serial(a.port, a.baud, timeout=1) as s:
        s.reset_input_buffer()
        while time.time() - start < a.timeout:
            line = s.readline().decode(errors="replace").strip()
            if line:
                print("UART:", line); seen.append(line)
                if a.expect in line:
                    junit(a.junit, True, line, time.time() - start)
                    print("SMOKE TEST PASSED"); return
    junit(a.junit, False, "\n".join(seen[-20:]) or "no UART output", time.time() - start)
    sys.exit(f"SMOKE TEST FAILED: '{a.expect}' not seen in {a.timeout}s")

if __name__ == "__main__":
    main()
