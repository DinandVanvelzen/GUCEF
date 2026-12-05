# Local LLM offload: lessons from use

Observations from delegating the work packages of [local-llm-offload.md](local-llm-offload.md) to the local LLM
(qwen3.8-flash-next-uncensored, one slot, agent trueforge without a shell). Each entry: what happens, and what it
suggests for the services or the workflow.

## Delegations

| Task | Time | Outcome after review |
|---|---|---|
| Extend a 130-line Python script (5 features, spec of about 250 words) | 132 s | Correct but one logic error: the comparison table divides totals of one group by counts of all groups |
| Question mode in two JavaScript files | 131 s | Correct as delivered |
| A forced argument in the MCP gate, with tests | 190 s | Code correct; one expected list in the new test wrong, found by running it |
| A small change in a 2550-line C++ file, exact prompt | 48 s | Correct as delivered |
| Five mechanical checks over a diff (300 lines of C++), rules spelled out | 124 s | Correct as delivered |
| A 45-line conventions file condensed from CLAUDE.md | 29 s | Text good; the write was emitted as prose, so nothing was saved (lesson 11) |
| One test case of 130 lines (both protocol versions, stub agent), cases spelled out | 305 s | Correct as delivered: passed on the first run |
| Build a GUCEF target (953 steps) in a clean checkout, shell and toolchain image | 243 s | Built; the answer reports it with the last lines of the build |
| Five framework test cases (+233 lines of C++), `verify` building the test app in the sandbox | 1307 s | Done in one attempt, 78 tool calls; all pass on the host |
| Five server test cases (+334 lines of C++), `verify` building and running them in the sandbox | 1745 s | `failed`, turn limit (106 tool calls); the change was complete, 3 of 5 pass, 2 failed on one wrong expectation, fixed in 2 lines |

## Lessons

1. **A precise prompt pays.** Naming the file, the method, the exact behaviour and the style gives diffs that need no
   rework. Loose points (what to divide by) are where the errors are.
2. **Tests the agent writes need a run.** Without a shell it cannot see that an expectation is wrong. A shell with the
   toolchain (WP3) or server-side `verify` (WP4) closes this.
3. **"No files were changed" is wrong on a dirty tree.** The change report compares `git status`, which stays the same
   when a file that is modified or untracked already changes again, so a successful change is reported as nothing. The
   snapshot of WP4 has to cover untracked files (`git stash create` alone does not).
4. **The diff of a dirty tree is useless to the reviewer.** The reviewer needs a `git diff <snapshot>` of their own, and a
   copy of the untracked files taken beforehand (WP4).
5. **The agent summary is long.** Most summaries restate the task in 25 to 35 lines. The at most 8 lines of WP4
   would save that on every delegation; the task text can ask for it until then.
6. **The progress lines are noise in the result.** 15 to 25 lines of `> read_file x: ok` come back per delegation.
   Only failed calls and a count are worth returning.
7. **A task that writes much new code in one edit fails as a whole.** An agent asked for test helpers plus four test
   cases read for six minutes and ended with "Output truncated: hit the 16384 token limit", changing nothing. Split
   such work into tasks of one or two functions and ask for several small edits. The agent could continue after a
   truncated answer ("write it in smaller edits") instead of failing the run, and the delegate tool description could
   say how large a task may be.
8. **Test code from the agent needs the same review as product code, before it runs.** A docker test it wrote picked
   the first TrueForge container of the machine and force-removed it at the end, which would end an unrelated delegated
   task. It passed on an idle machine. Test scripts run on the host: `verify` of WP4 belongs in the sandbox.
9. **Stubs the agent writes guess at the input.** A stub took the first space-separated word of the question, which
   holds a line break once paths are given; 8 assertions failed for one line. One build-and-run round found it.
10. **Delegation is quick next to the work it saves.** The WP1 tests (about 400 lines of C++ and Python) took four
    delegations of 150 to 300 s and one stub fix. The caller reads summaries and a test report.
11. **A tool call written as text counts as success.** One run ended with exit 0 and a final answer that held
    `<tool_call><function=edit_file>...` as prose; nothing was changed. The runner could treat such an answer as a
    failure, or send it back once. Check the change itself, not the exit code. It happened in 2 of about 15 runs,
    both times for a whole file or edit as the only action.

22. **A `verify` that runs only the new cases pays for itself.** Building and running the test app in the sandbox, with
    a short script that reads the result file for the new cases, makes VERIFY name the failing assertions: the review
    starts at them.
23. **`failed` with `turn limit` can hold a nearly finished change.** Writing tests that need a long build uses the 100
    turns. The reviewer reads VERIFY and CHANGES before discarding anything. A higher turn limit for tasks with
    `verify` is worth trying.
24. **Protocol details are guessed unless given.** The agent assumed a plain result has no `resultType`. A literal
    example response in the brief costs a few lines.
25. **A throwaway smoke script before delegating tests keeps the delegation clean.** Two minutes with a stub agent found
    a defect of the server; a test-writing agent that meets one spends its turns on it.

26. **A task that says "build" plus a `verify` builds twice.** The agent picks a build directory of its own, `verify`
    uses another: two full builds of 10 minutes each. The delegate tool could tell the agent that `verify` does the
    build, and name the directory.
27. **Build directories are worth keeping.** One combined tree over the targets in play (host and sandbox image each)
    takes about 3 minutes to fill on 28 cores and seconds per change afterwards.
28. **Ninja starts a job per host core in a container limited to 4 CPUs.** The sandbox could set the job count from its
    CPU limit.

## Measurements with `ask_local_llm`, agentic and direct

| Question | Mode | Time | Result |
|---|---|---|---|
| Which classes derive from CILogger (whole repository) | agent, 10 tool calls | 78 s | 7 of 7 with file:line, plus 5 in test headers; 2457 characters |
| The same, `paths` of all platform headers | direct | 25 s | wrong ("none"); the footer says 145 files did not fit, the answer itself does not |
| Map the tools of one 2900-line file | direct | 20 s | 3500 characters |
| The same | agent | 77 s | more detailed, 6000 characters; 3.7 times slower, so the guidance names `agentic: false` for it |

12. **The model ignores "say that files were not shown".** Only the footer of the server tells. A direct answer on a
    partial set should not be trusted for "there is none" questions.
13. **Design and test documents in the repository leak expected answers.** The agent found the document that states the
    truth of the first question and cited it. Controlled comparisons (WP0) need a checkout without `docs/design/`.
14. **Server instructions are about 1000 characters**, well under the 2000 of the design.
15. **The change report lists the whole dirty tree.** On a tree with 90 uncommitted entries every delegation returns
    about 100 lines of `git status` and `git diff --stat`, none of them needed when the task changed two files. WP4
    (change against a snapshot) removes this; it is a large share of the tokens of a delegation.
16. **The answer cap cuts a map of a large file.** The agent wrote more than 6000 characters for a file map; the
    question instructions ask for less than 5000.
17. **The agent searches for headers of other modules.** It guessed two include paths that do not exist before
    globbing. The conventions text names where module headers live.
18. **A pure function with spelled-out rules is the ideal delegation.** 120 s, no rework, 60 lines of prompt against
    300 lines of code.
19. **A test written to a spelled-out case list can pass for the wrong reason.** The scope case asserted that the file
    outside the scope was named, not that the file inside it was not; `src/**` matching nothing went unseen until a run
    with the model. Name the negative assertion in the brief.
20. **One run with the real model finds what stubs do not.** Task 1 with `verify`: one attempt, 22 s, VERIFY shows the
    passing test, and a wrong "outside scope" flag.
21. **The progress lines still fill the delegation result** of the installed server: a 300 s delegation returns well
    over 60 of them. The result format of WP4 replaces them with a count.

## Findings about the tooling around the work

- The build recipe of ProjectGenerator in CLAUDE.md (step 1) makes static libraries; the generator then cannot load its
  XML plugin, writes nothing and exits 0. `-DBUILD_SHARED_LIBS=ON` is needed.
- `run_and_digest` of the installed service allows `ninja`, `cmake --build`, `ctest` and `make`, not a CMake configure.
- `CString::Trim` leaves the line ending of the output of a git command in place.
- `CDataNode::operator==` compares the name and the attributes of a node, not its children: two trees that differ
  further down compare as equal.
- Claude Code declares the tasks extension in sessions that can take a result later: interactive terminal and Agent
  SDK sessions from 2.1.304, the VS Code extension and the desktop app from 2.1.331
  ([documentation](https://code.claude.com/docs/en/mcp)). An agentic `ask_local_llm` from the VS Code extension
  2.1.336 returns a task and runs in the background. `claude mcp list` and one-shot `claude -p` runs get no tasks, so
  they tell nothing about a session.
