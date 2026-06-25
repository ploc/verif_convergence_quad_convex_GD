SHELL := /bin/bash
SOURCES := $(wildcard *.c)
TIMEOUT = 5000
FRAMAC = /home/developer/.opam/4.14.1/bin/frama-c -wp -wp-prover alt-ergo,z3,cvc5 -wp-model real -wp-timeout $(TIMEOUT)

all: $(addprefix ../results/,$(SOURCES:.c=.run))

../results/%.onestep.log: %.c
	mkdir -p ../results
	{ time $(FRAMAC) -wp-prop='+one_step_contraction_norm' $< > ../results/$*.onestep.log; } 2> ../results/$*.onestep.time

../results/%.main.log: %.c
	mkdir -p ../results
	{ time $(FRAMAC) -wp-prop='-one_step_contraction_norm,-PowHelper' $< > ../results/$*.main.log; } 2> ../results/$*.main.time

../results/%.run: ../results/%.onestep.log ../results/%.main.log
	touch $@

clean:
	rm -rf results/*

.PRECIOUS: ../results/%.onestep.log ../results/%.main.log

