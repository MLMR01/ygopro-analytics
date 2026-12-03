# Licensing and distribution

The analytics repository has an existing [MIT license](../LICENSE). Verify terms separately for each upstream component and dataset before distribution.

| Component | Evidence | Packaging obligation |
| --- | --- | --- |
| Pinned OCGCore | [MIT license](https://github.com/Fluorohydride/ygopro-core/blob/e5ce3178a7d78d3d31de0ef40993cb83b34772ce/LICENSE) | Preserve the copyright and permission notice in distributed copies or substantial portions, including packaged binaries. |
| Lua 5.4.8 | [MIT license](https://www.lua.org/license.html) | Include its copyright and permission notice when bundling the runtime. |
| YGOPro reference application | [GPL v2 license text](https://github.com/Fluorohydride/ygopro/blob/b3301c9d56a401dc5364649b0995df1b3d810d65/LICENSE) | Keep the code as a reference. Review file notices and applicable GPL source obligations before copying or distributing covered code. |
| Pinned Yu-Gi-Oh! card scripts | [GPL v2 license text](https://github.com/Fluorohydride/ygopro-scripts/blob/cfbb14cdbf7b2095db543f2620eb2e88b0fb9220/LICENSE) | Review file-level notices and distribution of the host/script combination. Preserve notices and comply with applicable GPL source requirements for covered material. |
| SQLite | [Public-domain status](https://www.sqlite.org/copyright.html) | Track the actual downstream build and any packaging notices. |
| Card data, text and assets | [MyCard assessment candidate](https://github.com/mycard/ygopro-database/tree/91d921597cbef26a8acccc6e07921989b3829b6d) | Record provenance and check rights for each database, text or art asset separately. The technical database check did not establish redistribution rights. |

The distribution boundary for scripts and catalog data is open. Record the chosen packaging model, notices, source obligations, and asset provenance before a public bundle.
