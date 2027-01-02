# Development

## Repository

| Path | What |
| --- | --- |
| `yoto-mini.yaml` | The package – the whole device config |
| `yoto.yaml` | The short config users copy (`ref: stable`) |
| `dev.yaml` | Same package, with components and files from your clone |
| `components/` | Custom components |
| `sounds/`, `images/` | Chimes, toothbrush cues, pictures |
| `storage/` | Example files for the Yoto's storage |
| `wiki/` | These pages – published to the wiki by a workflow |
| `CHANGELOG.md`, `release.sh` | Releases |

## Working on it

Clone, add a `secrets.yaml` (git-ignored), and install **`dev.yaml`**. Every push and pull
request is validated and compiled by GitHub Actions.

## Releasing

1. Add a `## vX.Y.Z` section at the top of `CHANGELOG.md`; commit.
2. `./release.sh X.Y.Z` on `main` – pins the package to the tag, tags, moves `stable`, then
   puts `main` back to development.
3. `git push origin main vX.Y.Z stable`

The tag builds the released config straight from GitHub and publishes the release with its
changelog section. Pushing `stable` also republishes this wiki. Nothing but `release.sh`
should move `stable`.

## Editing the wiki

Edit the files in `wiki/` in the repo, not on the wiki itself – the workflow replaces the wiki
with the `wiki/` folder. To publish without a release: Actions → **Publish wiki** → Run
workflow.
