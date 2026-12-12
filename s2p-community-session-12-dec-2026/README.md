# From Chatting to Delegating

Talk at the **Tarcin S2P Community** session, Saturday 12 December 2026, 12:00-1:30 PM IST, on Google Meet.

What an AI agent actually does, how to prompt one well, and how to use Google Antigravity
without wasting its context. The live demo is an AI agent building a circuit inside the
MbedO simulator while I check every pin it writes.

## Contents

| Path | What it is |
| --- | --- |
| `slides/S2P-AI-Agents-and-Antigravity-Sweti-Yadav.pdf` | The 14-slide deck as presented (PDF export) |
| `slides/S2P-AI-Agents-and-Antigravity-Sweti-Yadav.pptx` | Editable PowerPoint version, with the demo clips embedded |
| `speaker-script/S2P-Speaker-Script-Sweti-Yadav.pdf` | Slide-by-slide speaking script for all 14 slides |
| `videos/01-antigravity-demo-narrated.mp4` | Antigravity answers a real prompt, end to end (slide 4) |
| `videos/02-mbedo-components-narrated.mp4` | The six parts of the circuit, one at a time (slide 9) |
| `videos/03-mbedo-block-build-narrated.mp4` | The flow being built block by block (slide 11) |
| `videos/04-mbedo-ultrasonic-distance-demo.mp4` | The finished sketch running on the board (slide 12) |

The script is the deck's own speaker notes, exported so it can be read on its own while presenting;
the same notes are inside the PPTX under View &gt; Notes Page.

The videos are embedded in the deck and play inside the slide in Present mode. A PDF export
cannot carry video, so they are here as separate files; the PPTX keeps the embedded clips.

## The talk, in order

1. **The shift.** A chatbot answers you; an agent finishes the job. Same model underneath - what changes is the tools and the loop.
2. **The loop.** Inspect, plan, act, read, repeat. Verification is a step inside the loop, not a favour at the end.
3. **The tool.** Google Antigravity puts the agent inside your files: the desktop app, the CLI (`agy`), the IDE extensions, and remote agents in the cloud.
4. **Prompting.** Four things a good prompt answers: goal, scope and inputs, constraints, verification.
5. **Before and after.** The same task with a vague prompt and with a concrete one that names the file, the breakpoint, the constraint and the check.
6. **Say it once.** Workspace `AGENTS.md`, global rules, skills, and `/learn` to save a correction as a rule.
7. **Tokens.** Context is RAM, not a hard drive: keep a small working set, `@`-mention files instead of pasting them, `/compact` long threads.
8. **Automation.** Describe the job and the schedule in one sentence; each run starts fresh, and unattended runs deny anything that would normally ask for approval.
9. **What it gave back.** The ultrasonic sketch, with the four pin constants it wrote: TRIG 9, ECHO 10, LED 6, BUZZER 7.
10. **The build.** Thirty-four blocks. The agent gave the order; I checked every pin it wrote.
11. **Over to you.** Three things to try on Monday: one prompt with all four parts, one weekly repeat moved into `/automation`, and your conventions in `AGENTS.md`.
12. **Thank you.**

## The honest limit

The agent could not drag a block on the MbedO canvas. It gave the order and wrote the pins;
I placed the blocks and wired the circuit, and the verification stayed human. A good share of
the session was showing what broke and why.

## Sources cited in the deck

- `antigravity.google/docs/learn/how-agents-work`
- `antigravity.google/docs/getting-started`
- `antigravity.google/docs/learn/prompting`
- `antigravity.google/docs/learn/context-and-tokens`
- `antigravity.google/docs/commands/automation`

---

Sweti Yadav - B.Tech CSE AIML Student, Tarcin Robotics Intern.
