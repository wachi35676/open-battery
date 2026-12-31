#!/usr/bin/env python3
"""Merges the latest BatteryHub into open-battery and settles everything that is always settled the same way.

    python scripts/sync-batteryhub.py            fetch BatteryHub, merge it (nothing is committed), then settle
    python scripts/sync-batteryhub.py --settle   only settle a merge that is already under way

BatteryHub (krisgfx9/Wireless-Device-Battery-Monitor) has the device support: its drivers, device tables,
HID code, languages and tests are taken over. The interface stays open-battery's own. The lists below say
which is which. What is left afterwards is printed: files both sides changed, to be merged by hand. Then
build with build-msvc.cmd, check `WirelessBattery.exe --list`, and commit the merge.
"""
import fnmatch
import os
import re
import subprocess
import sys

UPSTREAM = "https://github.com/krisgfx9/Wireless-Device-Battery-Monitor.git"
REF = "refs/up/main"

# open-battery's own version always wins.
OURS = [
    ".github/workflows/build.yml", ".github/FUNDING.yml", ".gitignore", ".gitattributes",
    "README.md", "CONTRIBUTING.md", "FORK_NOTES.md", "build.bat", "build-msvc.cmd",
    "installer/*", "res/*", "docs/images/*", "docs/screenshot.png",
    "src/main.cpp", "src/widget.cpp", "src/widget.h", "src/rename_dialog.cpp", "src/rename_dialog.h",
    "src/battery_history.cpp", "src/battery_history.h",
]

# In src/ itself (not src/drivers, not src/linux) only these come from BatteryHub: what the drivers need.
# Everything else BatteryHub has there is its own interface, updater or reporting, and is left out.
ENGINE = [
    "alert_rules.h", "brands.cpp", "brands.h", "coarse_level.h", "device_aliases.h", "device_prefs.cpp",
    "device_prefs.h", "devices.cpp", "devices.h", "headset_settings.h", "hid.cpp", "hid.h", "history_model.h",
    "i18n.cpp", "i18n.h", "json_output.h", "labels.cpp", "labels.h", "platform_compat.h", "power_json.h",
    "refresh_policy.h", "runtime_estimate.h", "voltage_charge.h",
]

# Parts of BatteryHub that open-battery does not carry.
LEFT_OUT = [
    ".forgejo/*", ".github/ISSUE_TEMPLATE/device-request.yml", ".github/workflows/announce.yml",
    ".github/workflows/cmake-linux.yml", ".github/workflows/device-bot-tests.yml",
    ".github/workflows/device-triage.yml", "CMakeLists.txt", "*/CMakeLists.txt", "cmake/*", "PRIVACY.md",
    "bucket/*", "msix/*", "native/*", "build-msvc.bat", "docs/releasing.md", "docs/device-bot.md",
    "docs/feature-roadmap.md", "docs/last-known-battery.md", "docs/yasb.md", "docs/wireless-battery-yasb.ps1",
    "scripts/auto_pr.py", "scripts/build-msix.ps1", "scripts/device_request.py", "scripts/pid_targets.json",
    "scripts/test_device_bot.py", "scripts/triage_device.py", "scripts/discord-release.py",
    "scripts/new-release-key.ps1", "scripts/release-key.psm1", "scripts/sign-release.ps1",
]


def git(*args, check=True):
    r = subprocess.run(["git", *args], capture_output=True, text=True, encoding="utf-8", errors="replace")
    if check and r.returncode:
        sys.exit(f"git {' '.join(args)} failed:\n{r.stderr}")
    return r.stdout


def lines(*args):
    return [l for l in git(*args).splitlines() if l]


def matches(path, patterns):
    return any(fnmatch.fnmatchcase(path, p) for p in patterns)


def drop(paths):
    paths = sorted(set(paths))
    for i in range(0, len(paths), 50):
        git("rm", "-qf", "--ignore-unmatch", "--", *paths[i:i + 50])


def without_missing(text):
    """A Makefile without the test commands for files that are not here."""
    out, dead = [], set()
    for cmd in re.findall(r"(?:[^\n]*\\\n)*[^\n]*\n", text):
        files = re.findall(r"(?:src|tests)/[\w/]+\.cpp", cmd)
        if cmd.startswith("\t") and any(not os.path.exists(f) for f in files):
            dead.update(re.findall(r"-o (build/\w+\.exe)", cmd))
        elif not (cmd.startswith("\t") and any(f"./{d}" in cmd for d in dead)):
            out.append(cmd)
    return "".join(out)


def makefiles():
    """BatteryHub's Makefiles without what is left out, plus open-battery's own test."""
    text = git("show", f"{REF}:Makefile")
    text = re.sub(r"\ntest-update-[a-z]+:.*?(?=\n\S)", "", text, flags=re.S)
    text = re.sub(r" test-update-[a-z]+", "", text)
    text = text.replace(" native/*.h", "").replace(" res/kris.jpg", "")
    text = text.replace("tests/CMakeLists.txt", "linux/Makefile.linux")
    text = text.replace(" -lwinhttp", "").replace(" -ldcomp", " -ldwrite")
    text = without_missing(text)
    own = "headset_charge_estimate_test"
    text = re.sub(r"(\ntest:[^\n]*\n\t@mkdir -p build\n)", lambda m: m[1] +
                  f"\t$(CXX) -std=c++17 -O2 -Wall -Wextra tests/{own}.cpp -o build/{own}.exe\n\t./build/{own}.exe\n", text)
    linux = without_missing(git("show", f"{REF}:linux/Makefile.linux"))
    for name, content in (("Makefile", text), ("linux/Makefile.linux", linux)):
        with open(name, "w", encoding="utf-8", newline="\n") as f:
            f.write(content)
        git("add", name)


# Said at the top of the device list, which is otherwise BatteryHub's own.
README_NOTE = """
This list is BatteryHub's, whose device drivers this app uses. Different here:

- **Redragon King Pro 4K** (4K receiver `3554:F54F` and USB cable `3554:F54D`): added here, tested.
- **Logitech G headsets that only report a voltage** (such as the G733): the level is estimated while they charge.
- **Logitech G435**: not read here.

"""


def readme():
    """The device list, the Linux part and the credits follow BatteryHub; the rest of the README is our own."""
    def section(text, title):
        m = re.search(rf"^## {title}[^\n]*\n.*?(?=^## |\Z)", text, re.S | re.M)
        return m[0]
    theirs = git("show", f"{REF}:README.md")
    with open("README.md", encoding="utf-8") as f:
        text = f.read()
    for title in ("Supported devices", "Linux", "Credits"):
        new = section(theirs, title)
        if title == "Supported devices":
            head, body = new.split("\n", 1)
            new = head + "\n" + README_NOTE + body.lstrip("\n")
        text = text.replace(section(text, title), new)
    with open("README.md", "w", encoding="utf-8", newline="\n") as f:
        f.write(text)
    git("add", "README.md")


def settle(fresh):
    ours = set(lines("ls-tree", "-r", "--name-only", "HEAD"))
    now = set(lines("ls-files"))
    open_files = set(lines("diff", "--name-only", "--diff-filter=U"))
    for p in sorted(ours):
        if matches(p, OURS) and (fresh or p in open_files):  # a second run keeps edits made since
            git("checkout", "HEAD", "--", p)
    gone = [p for p in now if p not in ours and matches(p, OURS)]
    gone += [p for p in now if matches(p, LEFT_OUT)]
    gone += [p for p in now if p not in ours and re.fullmatch(r"src/[^/]+", p) and p[4:] not in ENGINE]
    drop(gone)

    # Tests of what was left out cannot be built: a test whose own includes are missing goes too.
    broken = []
    for p in lines("ls-files", "tests"):
        if not p.endswith(".cpp") or not os.path.exists(p):
            continue
        text = open(p, encoding="utf-8", errors="replace").read()
        for inc in re.findall(r'^\s*#include "([^"]+)"', text, re.M):
            name = os.path.normpath(os.path.join("tests", inc))
            if inc.startswith("../") and not os.path.exists(name) and "version.h" not in inc:
                broken.append(p)
                break
    drop(broken)
    makefiles()
    readme()

    print("Left out:", len(set(gone)), "files,", len(broken), "tests")
    left = lines("diff", "--name-only", "--diff-filter=U")
    print("To merge by hand:" if left else "No conflicts left.")
    for p in sorted(set(left)):
        print("  ", p)


def main():
    os.chdir(git("rev-parse", "--show-toplevel").strip())
    if "--settle" not in sys.argv:
        if git("status", "--porcelain", "--untracked-files=no").strip():
            sys.exit("Commit or undo your changes first.")
        git("fetch", "--no-tags", UPSTREAM, f"+refs/heads/main:{REF}")
        new = lines("log", "--oneline", f"HEAD..{REF}")
        if not new:
            print("Already up to date with BatteryHub.")
            return
        print(len(new), "new commits from BatteryHub")
        git("merge", "--no-commit", "--no-ff", REF, check=False)
    settle("--settle" not in sys.argv)


main()
