# Dreamcast button prompts: regenerate (build time) and verify. Output sheets in build-buttons/sheets.
# usage: tools/memguard.sh 1000 make -C tests/buttons
A = ../../assets
PY = python3 -I
check:
	$(PY) $(A)/tools/buttons/gen_buttons.py $(A)
	$(PY) check_buttons.py $(A) ../../build-buttons/sheets
survey:   # content survey of every SVR/FTE/FCO (incremental cache in build-buttons/survey)
	cd $(A) && $(PY) tools/buttons/survey.py ../build-buttons/survey
.PHONY: check survey
