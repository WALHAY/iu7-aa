READY = ./ready

$(READY)/report.pdf :
	@mkdir -p $(READY)
	@cd report && \
		pdflatex report.tex &&\
		pdflatex report.tex
	@gs -sDEVICE=pdfwrite \
        -dCompatibilityLevel=1.4 \
        -dNOPAUSE \
        -dOptimize=true \
        -dQUIET \
        -dBATCH \
        -dRemoveUnusedFonts=true \
        -dRemoveUnusedImages=true \
        -dOptimizeResources=true \
        -dDetectDuplicateImages \
        -dCompressFonts=true \
        -dEmbedAllFonts=true \
        -dSubsetFonts=true \
        -dPreserveAnnots=true \
        -dPreserveMarkedContent=true \
        -dPreserveOverprintSettings=true \
        -dPreserveHalftoneInfo=true \
        -dPreserveOPIComments=true \
        -dPreserveDeviceN=true \
        -dMaxInlineImageSize=0 \
        -sOutputFile="$@" \
        "report/report.pdf"

$(READY)/stud-unit-test-report.json:
	@mkdir -p $(READY)
	@cd code && make unit-testing
	@cp code/unit-report.json $@

$(READY)/app-cli-debug:
	@mkdir -p $(READY)
	@cd code && make build-debug
	@cp code/build/lab06 $@

$(READY)/app-cli-release:
	@mkdir -p $(READY)
	@cd code && make build-release
	@cp code/build/lab06 $@

.PHONY: clean

clean:
	@rm -rf $(READY)
	@cd code && make clean
