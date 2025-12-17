READY = ready

$(READY)/report.pdf: report/report.pdf
	mkdir -p $(READY)
	cp $< $(READY)/report.pdf

$(READY)/stud-unit-test-report.json:
	mkdir -p $(READY)
	cd code && make unit-testing
	cp code/unit-report.json $@

.PHONY: clean

clean:
	rm -r $(READY)
	cd code && make clean
