"""Flash a FRDM-KL25Z board from a self-hosted agent.

Two methods:
  msd   - copy the .bin to the OpenSDA/DAPLink USB drive (label FRDM-KL25Z, DAPLINK or MBED)
  pyocd - python -m pip install pyocd ; uses: pyocd flash -t kl25z <bin>

Usage:  python hil/flash_kl25z.py --bin firmware/kl25z/brake_demo.bin --method msd
"""
import argparse, os, shutil, string, subprocess, sys, time

LABELS = {"FRDM-KL25Z", "DAPLINK", "MBED"}

def find_msd_drive():
    if os.name == "nt":
        import ctypes
        for letter in string.ascii_uppercase:
            root = f"{letter}:\\"
            if not os.path.exists(root):
                continue
            name = ctypes.create_unicode_buffer(261)
            ok = ctypes.windll.kernel32.GetVolumeInformationW(root, name, 261, None, None, None, None, 0)
            if ok and name.value.upper() in LABELS:
                return root
    else:
        for base in ("/media", "/run/media", "/Volumes"):
            for dirpath, dirnames, _ in os.walk(base):
                for d in dirnames:
                    if d.upper() in LABELS:
                        return os.path.join(dirpath, d)
                if dirpath.count(os.sep) > 4:
                    break
    return None

def main():
    ap = argparse.ArgumentParser()
    ap.add_argument("--bin", required=True)
    ap.add_argument("--method", choices=["msd", "pyocd"], default="msd")
    a = ap.parse_args()
    if not os.path.isfile(a.bin):
        sys.exit(f"binary not found: {a.bin}")
    if a.method == "pyocd":
        subprocess.run(["pyocd", "flash", "-t", "kl25z", a.bin], check=True)
    else:
        drive = find_msd_drive()
        if not drive:
            sys.exit("FRDM-KL25Z drive not found - is the board connected via the OpenSDA USB port?")
        print(f"copying {a.bin} -> {drive}")
        shutil.copy(a.bin, os.path.join(drive, os.path.basename(a.bin)))
        print("waiting for the board to reboot ...")
        time.sleep(8)
    print("FLASH OK")

if __name__ == "__main__":
    main()
