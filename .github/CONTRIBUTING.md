# Contributing

This document describes how you can contribute to Exteraless Desktop.

**Table of Contents**

* [What contributions are accepted](#what-contributions-are-accepted)
* [What won't be accepted](#what-wont-be-accepted)
* [Build instructions](#build-instructions)
* [How to get your pull request accepted](#how-to-get-your-pull-request-accepted)
  * [Keep your pull requests limited to a single issue](#keep-your-pull-requests-limited-to-a-single-issue)
  * [Don't mix code changes with whitespace cleanup](#dont-mix-code-changes-with-whitespace-cleanup)
  * [Keep your code simple!](#keep-your-code-simple)
  * [Test your changes!](#test-your-changes)
  * [Write a good commit message](#write-a-good-commit-message)

## What contributions are accepted

Bug fixes, improvements and documentation updates for Exteraless Desktop are welcome. Push your changes to your fork and [submit a pull request][pr] against the `main` branch.

## What won't be accepted

The following pull requests will be closed:

* **Upstream base updates** — PRs updating the fork base to newer Telegram Desktop or AyuGram Desktop. Upstream merges are handled by the maintainers.
* **Complete slop PRs** — low-effort or AI-generated changes with walls of text in the PR body, massive unfocused changes, or unrelated rebranding.
* **Automated bulk PRs** — PRs automatically created in bulk by bots or AI agents.

## Build instructions

See the [build instructions][build_instructions] for Linux, macOS and Windows, and [api_credentials.md][api_credentials] for API credentials.

## How to get your pull request accepted

We want to improve Exteraless Desktop with your contributions. To keep the project stable and reviewable, follow these rules.

### Keep your pull requests limited to a single issue

Pull requests should be as small and atomic as possible. Large, wide-sweeping changes in a pull request will be **rejected**, with comments asking to isolate the specific change. Some examples:

* If you are making spelling corrections in the docs, don't modify other files.
* If you are adding new functions, don't clean up unrelated functions. That cleanup belongs in another pull request.

### Don't mix code changes with whitespace cleanup

If you change two lines of code and correct 200 lines of whitespace issues in a file, the diff becomes unreadable and will be **rejected**. Whitespace cleanup belongs in its own pull request.

### Keep your code simple!

Keep your code as clean and straightforward as possible. Prefer clear names:

* `opacity` instead of `o`
* `placeholder` instead of `ph`
* `myFunctionThatDoesThings()` instead of `mftdt()`

### Test your changes!

Before you submit a pull request, build and test your changes. Verify that Exteraless Desktop still works and your changes don't cause other issues or crashes.

### Write a good commit message

* Explain why you make the change. See [How to Write a Git Commit Message][commit_message].
* Use one concise subject line; add a short body only when the subject can't carry the change.
* If you fix an issue, close it with [one of the supported keywords][closing-issues-via-commit-messages], for example `Fix #545`.

[pr]: https://github.com/Exteraless-Desktop/exteralessDesktop/compare
[build_instructions]: https://github.com/Exteraless-Desktop/exteralessDesktop/tree/main/docs
[api_credentials]: https://github.com/Exteraless-Desktop/exteralessDesktop/blob/main/docs/api_credentials.md
[commit_message]: https://cbea.ms/git-commit/
[closing-issues-via-commit-messages]: https://docs.github.com/en/issues/tracking-your-work-with-issues/using-issues/linking-a-pull-request-to-an-issue
