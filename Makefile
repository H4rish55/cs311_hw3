# ---------------------------------------------------------
# CS311 - Fall 2025
# CPU Scheduling Simulator (with Instructor Reference)
# ---------------------------------------------------------

CC      = gcc
CFLAGS  = -std=c17 -Wall -Wextra -O2

# Workload files (must already exist)
WL_SMALL = workload_10.txt
WL_LARGE = workload_100.txt

# Output directory for logs
RESULTS_DIR = results

# Detect GNU diff for color support
HAVE_GNU_DIFF := $(shell diff --version 2>/dev/null | grep -qi "GNU diffutils" && echo yes || echo no)
ifeq ($(HAVE_GNU_DIFF),yes)
  DIFFSIDE = diff --color=always -y -W 160
else
  DIFFSIDE = diff -y -W 160
endif

# Default target: build student simulator
all: sched

sched: sched.c sched_min.h
	$(CC) $(CFLAGS) sched.c -o sched

# ---------------------------------------------------------
# Run small workload with each algorithm (student version)
# ---------------------------------------------------------
run-fcfs: sched
	./sched --file $(WL_SMALL) --alg FCFS

run-sjf: sched
	./sched --file $(WL_SMALL) --alg SJF

run-prio: sched
	./sched --file $(WL_SMALL) --alg PRIO

run-rr: sched
	./sched --file $(WL_SMALL) --alg RR --quantum 3

# ---------------------------------------------------------
# Run large workload (student version)
# ---------------------------------------------------------
run-large-fcfs: sched
	./sched --file $(WL_LARGE) --alg FCFS

run-large-sjf: sched
	./sched --file $(WL_LARGE) --alg SJF

run-large-prio: sched
	./sched --file $(WL_LARGE) --alg PRIO

run-large-rr: sched
	./sched --file $(WL_LARGE) --alg RR --quantum 4

# ---------------------------------------------------------
# Run all tests and save student output logs
# ---------------------------------------------------------
.PHONY: run-all run-all-gold compare check-data clean clean-results

run-all: sched check-data
	@mkdir -p $(RESULTS_DIR)
	@echo "== Running small workload ($(WL_SMALL)) [student] =="
	@./sched --file $(WL_SMALL) --alg FCFS              > $(RESULTS_DIR)/student_10_fcfs.txt
	@./sched --file $(WL_SMALL) --alg SJF               > $(RESULTS_DIR)/student_10_sjf.txt
	@./sched --file $(WL_SMALL) --alg PRIO              > $(RESULTS_DIR)/student_10_prio.txt
	@./sched --file $(WL_SMALL) --alg RR --quantum 3    > $(RESULTS_DIR)/student_10_rr.txt
	@echo "== Running large workload ($(WL_LARGE)) [student] =="
	@./sched --file $(WL_LARGE) --alg FCFS              > $(RESULTS_DIR)/student_100_fcfs.txt
	@./sched --file $(WL_LARGE) --alg SJF               > $(RESULTS_DIR)/student_100_sjf.txt
	@./sched --file $(WL_LARGE) --alg PRIO              > $(RESULTS_DIR)/student_100_prio.txt
	@./sched --file $(WL_LARGE) --alg RR --quantum 4    > $(RESULTS_DIR)/student_100_rr.txt
	@echo "Student results saved in $(RESULTS_DIR)/"

# ---------------------------------------------------------
# Instructor "gold" executable comparison runs
# ---------------------------------------------------------
run-all-gold: check-data
	@mkdir -p $(RESULTS_DIR)
	@echo "== Running small workload ($(WL_SMALL)) [gold] =="
	@./schedgold --file $(WL_SMALL) --alg FCFS              > $(RESULTS_DIR)/gold_10_fcfs.txt
	@./schedgold --file $(WL_SMALL) --alg SJF               > $(RESULTS_DIR)/gold_10_sjf.txt
	@./schedgold --file $(WL_SMALL) --alg PRIO              > $(RESULTS_DIR)/gold_10_prio.txt
	@./schedgold --file $(WL_SMALL) --alg RR --quantum 3    > $(RESULTS_DIR)/gold_10_rr.txt
	@echo "== Running large workload ($(WL_LARGE)) [gold] =="
	@./schedgold --file $(WL_LARGE) --alg FCFS              > $(RESULTS_DIR)/gold_100_fcfs.txt
	@./schedgold --file $(WL_LARGE) --alg SJF               > $(RESULTS_DIR)/gold_100_sjf.txt
	@./schedgold --file $(WL_LARGE) --alg PRIO              > $(RESULTS_DIR)/gold_100_prio.txt
	@./schedgold --file $(WL_LARGE) --alg RR --quantum 4    > $(RESULTS_DIR)/gold_100_rr.txt
	@echo "Gold results saved in $(RESULTS_DIR)/"

# ---------------------------------------------------------
# Side-by-side comparisons (colored if GNU diff)
# ---------------------------------------------------------
compare: run-all run-all-gold
	@echo "== Side-by-side diffs (student vs gold) =="
	@echo "--- Small: FCFS ---";      $(DIFFSIDE) $(RESULTS_DIR)/student_10_fcfs.txt $(RESULTS_DIR)/gold_10_fcfs.txt || true
	@echo "--- Small: SJF  ---";      $(DIFFSIDE) $(RESULTS_DIR)/student_10_sjf.txt  $(RESULTS_DIR)/gold_10_sjf.txt  || true
	@echo "--- Small: PRIO ---";      $(DIFFSIDE) $(RESULTS_DIR)/student_10_prio.txt $(RESULTS_DIR)/gold_10_prio.txt || true
	@echo "--- Small: RR   ---";      $(DIFFSIDE) $(RESULTS_DIR)/student_10_rr.txt   $(RESULTS_DIR)/gold_10_rr.txt   || true
	@echo
	@echo "Tip: Use 'make run-all' and 'make run-all-gold' separately if you want logs only."

# ---------------------------------------------------------
# Verify workload data & gold binary exist
# ---------------------------------------------------------
check-data:
	@test -f "$(WL_SMALL)" || (echo "Missing $(WL_SMALL). Place it in this directory."; exit 1)
	@test -f "$(WL_LARGE)" || (echo "Missing $(WL_LARGE). Place it in this directory."; exit 1)
	@test -x "./schedgold" || (echo "Missing instructor executable 'schedgold' or not executable."; exit 1)

# ---------------------------------------------------------
# Cleanup
# ---------------------------------------------------------
clean:
	rm -f sched

clean-results:
	rm -rf $(RESULTS_DIR)

