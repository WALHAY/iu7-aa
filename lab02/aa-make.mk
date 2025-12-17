READY = ready

$(READY)/report.pdf: report/report.pdf
	mkdir -p $(READY)
	cp $< $(READY)/report.pdf

$(READY)/stud-unit-test-report.json:
	mkdir -p $(READY)
	cd code && make unit-testing
	cp code/unit-report.json $@

.PHONY: clean app-tui-release app-tui-debug app-cli-release app-cli-debug

$(READY)/app-tui-release:
	mkdir -p $(READY)
	cd code && make app-tui -B
	cp code/out/app-tui $@

$(READY)/app-tui-debug:
	mkdir -p $(READY)
	cd code && make app-tui BUILD=debug -B
	cp code/out/app-tui $@

$(READY)/app-cli-release:
	mkdir -p $(READY)
	cd code && make app-cli -B
	cp code/out/app-cli $@

$(READY)/app-cli-debug:
	mkdir -p $(READY)
	cd code && make app-cli BUILD=debug -B
	cp code/out/app-cli $@

clean:
	rm -r $(READY)
	cd code && make clean
