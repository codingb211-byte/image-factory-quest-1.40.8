import glob
import json
import os
import sys
import zipfile
from pathlib import Path

root = Path(__file__).resolve().parents[2]
os.chdir(root)

qpm = json.loads((root / "qpm.json").read_text())
template = json.loads((root / "mod.template.json").read_text())

env_so = os.environ.get("SO_FILE")
if env_so:
    library = (root / env_so).resolve()
else:
    matches = glob.glob("build/**/libimagefactoryquest.so", recursive=True)
    if not matches:
        sys.exit("Could not find build/**/libimagefactoryquest.so")
    library = (root / matches[0]).resolve()

if not library.is_file():
    sys.exit(f"Compiled library not found: {library}")

template["version"] = qpm["info"]["version"]
template["modFiles"] = [library.name]
output = root / f"ImageFactoryQuest-{template['version']}.qmod"

with zipfile.ZipFile(output, "w", zipfile.ZIP_DEFLATED) as qmod:
    qmod.write(library, library.name)
    qmod.writestr("mod.json", json.dumps(template, indent=2))

print(output)