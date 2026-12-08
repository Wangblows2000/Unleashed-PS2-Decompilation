# Dreamcast button prompts: regenerate (build time) and verify. Output sheets in build-buttons/sheets.
# usage: tools/memguard.sh 1000 make -C tests/buttons
#        tools/memguard.sh 3000 make -C tests/buttons audit AFS=<built DC ONEPS2.AFS>   (coverage audit, see below)
#        tools/memguard.sh 3000 make -C tests/buttons pvn AFS=<built DC ONEPS2.AFS>     (prompts as PVN1 leaves)
A = ../../assets
PY = python3 -I
AFS ?= $(A)/converted/disc/ONEPS2.AFS
check:
	$(PY) $(A)/tools/buttons/gen_buttons.py $(A)
	$(PY) check_buttons.py $(A) ../../build-buttons/sheets
survey:   # content survey of every SVR/FTE/FCO (incremental cache in build-buttons/survey)
	cd $(A) && $(PY) tools/buttons/survey.py ../build-buttons/survey
# coverage audit of what the game binds: every .svr / .fte atlas / .fco of the built DC AFS decoded through the PVN1
# leaf path; --cal first (detectors must find every known prompt texture), then exit 1 on any remaining PS2 prompt.
# OVERLAY=<gen_buttons output dir> audits the AFS as the build would store it with that prompts.csv.
audit:
	$(PY) $(A)/tools/buttons/audit_afs.py $(A) $(AFS) ../../build-buttons/audit --cal
	$(PY) $(A)/tools/buttons/audit_afs.py $(A) $(AFS) ../../build-buttons/audit $(if $(OVERLAY),--overlay $(OVERLAY))
# every substituted prompt texture stored in the AFS as its exact 'btn' PVN1 leaf (PAL4 / PAL8, no VQ, not baked by the
# T4 plan), no PS2 original left, then check_buttons.py on the decoded leaves (tests/pvr/check_btn_pvn.py ASSETS DC.AFS
# OUT [PVRTEX_OUT], PVRTEX_OUT default build-pvr/pvrtex)
pvn:
	$(PY) ../pvr/check_btn_pvn.py $(A) $(AFS) ../../build-buttons/pvn
.PHONY: check survey audit pvn
