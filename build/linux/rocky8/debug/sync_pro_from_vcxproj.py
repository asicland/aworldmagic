#!/usr/bin/env python3
import subprocess
import sys
from pathlib import Path

common = Path(__file__).resolve().parent.parent.parent / "common" / "sync_pro_from_vcxproj.py"
sys.exit(subprocess.call([sys.executable, str(common)]))
