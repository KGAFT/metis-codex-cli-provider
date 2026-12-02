# Arm Metis Codex CLI provider


> [!WARNING]
> This is vibecoded!

Run Arm Metis reviews using the ChatGPT account already signed in to Codex CLI. Metis sends review prompts to `codex exec` and validates structured results in its own review pipeline. The connector uses the CLI's saved login and reports Codex token counts in Metis. [Codex non-interactive mode](https://developers.openai.com/codex/noninteractive)

## Install

Use Python 3.12 or later and install this provider in the same environment as Arm Metis 2.1.x. The connector targets Codex CLI 0.172.0.

```bash
codex login status  # Run codex login if you need to sign in with ChatGPT.
uv pip install --python /path/to/metis/.venv/bin/python --no-deps /path/to/metis-connector
```

Arm Metis loads the plugin through its chat provider entry point. [Arm Metis provider documentation](https://github.com/arm/metis/blob/main/docs/providers/adding-new-provider.md)

## Review a project

Select [metis-codex.yaml](metis-codex.yaml) explicitly. Change `llm_provider.model` to a Codex model available to your ChatGPT account. Set `llm_provider.executable` if `codex` is outside your PATH.

```bash
metis --config /path/to/metis-connector/metis-codex.yaml \
  --codebase-path /path/to/project --interactive
```

At the Metis prompt, run `review_file src/main.c`, `review_dir src`, or `review_code`. You can also omit `--interactive` and pass `--output-file review.sarif` to run a whole-project review.

Each model request runs in a fresh temporary directory with shell tools, web search, and plugins disabled. Metis sends source excerpts to Codex, and requests count against your ChatGPT Codex usage. The supplied graph runs review and deduplication using text and structured responses. Metis workflows that use model tools or embeddings require a provider that implements those interfaces. Codex CLI controls sampling and output budgets.

## Test with the C fixture

[fixtures/main.c](fixtures/main.c) contains nine deliberate memory-safety bugs for static review, including stack and heap buffer overflows, out-of-bounds reads, use-after-free, and double-free. The vulnerable functions are dormant when `main()` runs.

After installing the connector, run this from the connector directory to review the fixture and save a SARIF report:

```bash
PYTHONPATH="$PWD/src${PYTHONPATH:+:$PYTHONPATH}" \
  metis --config metis-codex.yaml --codebase-path fixtures \
  --verbose --log-level INFO --output-file fixture-review.sarif
```

## Diagnose a slow review

Run the same Metis command with `--verbose --log-level INFO` to see the active stage and when each Codex subprocess starts and exits. A whole-project review can make several calls. `llm_provider.timeout` limits each call in seconds. Set `metis_engine.llm_max_retries` to `0` to turn off transport retries while diagnosing timeouts.
