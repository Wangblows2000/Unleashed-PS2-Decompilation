"""Refresh inventory.tsv status columns from analysis/matches evidence only (no Ghidra export needed).
Usage (repo root): python3 -I tools/session/refresh_inventory.py"""
import csv, sys
from pathlib import Path
R = Path(__file__).resolve().parents[2]
sys.path.insert(0, str(R / 'tools' / 'scripts'))
import build_inventory as b
rows = list(csv.DictReader(b.INV.open(), delimiter='\t'))
b.apply_evidence(rows)
with b.INV.open('w', newline='') as f:
    w = csv.DictWriter(f, b.COLS, delimiter='\t', lineterminator='\n'); w.writeheader(); w.writerows(rows)
print('inventory', len(rows), 'rows;', sum(r['status'] == 'MATCHED' for r in rows), 'MATCHED')
