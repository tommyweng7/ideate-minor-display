# Sources & Credits

## Primary records

- [Dewberries: IDeATe Minor Display for Ryan](https://sites.google.com/andrew.cmu.edu/60-223-f26/client-project-documentation/dewberries-ideate-minor-display-for-ryan) — original narrative, photographs, diagrams, and two firmware code blocks; retrieved November 27, 2026.
- [Linked design folder](https://drive.google.com/drive/folders/1Xd7MFAL7gTgxZUEas2AbJ7eL3j28m_Wq) — original SolidWorks part, Scotty DXF archive, and laser-cut test files.
- [Portfolio project page](https://tom-weng-portfolio.thomasjweng2019.chatgpt.site/art/cmu-minor-display/) — owner-maintained presentation and current placement context.

Project team: **Dewberries (Maya, Selina, Tommy)**. Client: **Ryan McKelvey**, IDeATe academic coordinator. This repository is organized by Tom Weng; it does not assign sole authorship to him or infer undocumented individual responsibilities.

## Firmware recovery

The two published code blocks were saved as Arduino sketches. Nonbreaking spaces were normalized to ordinary spaces, redundant blank lines collapsed, and a trailing newline added. Logic and original comments were preserved.

| File | SHA-256 |
| --- | --- |
| `card_lift_reference.ino` | `668f9f80639dd078501ac132f53870debe53495b610b7084715bed1f095654f5` |
| `scotty_animated.ino` | `56de3b8464455846e1630003b2e44039bbf876e5e07730bbbc180c4ccb5f479a` |

The card-lift header is dated November 16, 2026. The Scotty header contains October 12, 2023, despite appearing in the 2026 project documentation; the apparent stale date is preserved rather than silently corrected. Both headers retain their original ChatGPT/OpenAI assistance attribution and public-domain statements.

## Repository additions

README, navigation, setup/compile scripts, hardware inventory, and explanatory documentation were generated with AI assistance from the published records and reviewed against the recovered code. Architectural diagrams summarize the source. Build suggestions and future work are explicitly distinguished from completed implementation.

Images and the short demo clip were copied from the existing portfolio's project assets, derived from the original project documentation. They are credited to the project team; this repository does not grant a new license to them. Hardware file hashes and canonical source locations are recorded in [the source manifest](../hardware/source-manifest.json).
