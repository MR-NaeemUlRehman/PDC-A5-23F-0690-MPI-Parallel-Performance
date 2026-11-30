# How to make the commits (run ONE step per session, on different days/times)

## One-time setup (Git for Windows, or `sudo apt install git`)
```bash
git config --global user.name  "Your Name"
git config --global user.email "your-github-email@example.com"
```
Create an EMPTY **public** repo on github.com named `PDC-A4-23F-0690` (no README), then in the project folder:
```bash
cd PDC-A4-23F-0690
git init -b main
git remote add origin https://github.com/<your-username>/PDC-A4-23F-0690.git
```
(When pushing, GitHub asks for a username and a Personal Access Token as the password: GitHub → Settings → Developer settings → Tokens.)

## The 14 commits — do one or two per session, then `git push`
```bash
# 1
git add .gitignore requirements.txt
git commit -m "Initial commit: add .gitignore and requirements.txt"
# 2
git add mpi/q1/common.h mpi/q1/prog1A_chain.c
git commit -m "Add Program 1A: point-to-point message chain with MPI_Send/MPI_Recv"
# 3
git add mpi/q1/prog1B_ring.c
git commit -m "Add Program 1B: ring with blocking (even/odd ordering) and non-blocking versions"
# 4
git add mpi/q1/prog1C_alltoall.c
git commit -m "Add Program 1C: deadlock-free all-to-all exchange using Send/Recv rounds"
# 5
git add mpi/q2/common.h mpi/q2/prog2A_sum.c
git commit -m "Add Program 2A: parallel array sum with MPI_Scatter and MPI_Reduce"
# 6
git add mpi/q2/prog2B_primes.c
git commit -m "Add Program 2B: distributed prime counter with MPI_Bcast and MPI_Gather"
# 7
git add mpi/q2/prog2C_matvec.c
git commit -m "Add Program 2C: matrix-vector multiply with Bcast, Scatter, Gather"
# 8
git add src/workload.py
git commit -m "Add serial and multiprocessing Monte-Carlo pi workload"
# 9
git add src/benchmark.py
git commit -m "Add benchmark timing loop writing raw_timings.csv"
# 10
git add src/metrics.py
git commit -m "Add metrics engine: speedup, efficiency, cost, overhead, serial fraction, isoefficiency"
# 11
git add src/plot.py
git commit -m "Add plotting script: time, speedup with ideal line, efficiency, overhead"
# 12
git add src/main.py
git commit -m "Add main.py end-to-end runner and dashboard figure"
# 13
git add results figures mpi/mpi_outputs.txt
git commit -m "Add generated results, figures and MPI program outputs"
# 14
git add README.md COMMIT_COMMANDS.md
git commit -m "Write README with specs, results table, figures and analysis"

git push -u origin main      # run after each session
```
Check history anytime with `git log --oneline --date=iso --format="%h %ad %s"`.
Do NOT backdate commits or push everything in one go — that gives ZERO marks for Part D(iii).

## No Git on your PC? (low disk space)
Use the GitHub website instead: repo → **Add file → Upload files**, upload only the files of one step, type that step's message in "Commit changes", click Commit. Each upload is a separate commit with a real timestamp.

## Final submission zip (after all commits, from the folder ABOVE the project)
```bash
zip -r PDCA4-23F-0690.zip PDC-A4-23F-0690      # includes the hidden .git folder
```
Put the repo link at the top of your PDF and post it on Google Classroom.
