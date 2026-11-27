# Online Voting System (C Mini-Project + Web Prototype)

A complete C programming mini-project implementing a secure, file-backed console voting system alongside an interactive HTML/CSS/JS web prototype (**CivicPulse**).

## Live Web Demo
[Open CivicPulse Voting System](https://arwinderpal320-prog.github.io/Online-Voting-System-/)

## Features
- **Voter Verification & Duplicate Prevention:** Validates registered Voter IDs and blocks repeat voting (`has_voted` flag).
- **Admin Dashboard (PIN Protected):** Add candidates, register new voters, view live vote percentages, and reset election data.
- **Persistent Storage (C):** Uses binary file handling (`candidates.dat` and `voters.dat`) so votes survive program restarts.
- **Automatic Tie Detection:** Identifies and reports multi-candidate ties accurately instead of defaulting to the first candidate.

## How to Compile & Run the C Program
```bash
gcc main.c -o voting_app
./voting_app
