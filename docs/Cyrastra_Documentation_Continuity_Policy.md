# Cyrastra — Documentation Continuity & Source Preservation Policy

**Version:** 1.0  
**Status:** Accepted operational policy  
**Adopted:** 2026-12-19  
**Scope:** All normative specifications, architecture decisions, audits, technical registers, roadmaps, and project-memory documents.

## 1. Purpose

Prevent loss, ambiguity, silent replacement, and provenance drift in the Cyrastra documentation corpus. A document is a project artifact, not merely chat context. Its authoritative copy must be stored in the repository and traceable through the registry.

## 2. Canonical source of truth

1. The Git repository is the canonical durable source for project documentation.
2. The active integration branch is `develop`; task-specific work is performed on a named working branch and reviewed before integration.
3. Personal Library, chat attachments, WritingBlocks, and exported DOCX/PDF files are convenience or archival copies. They must not be the only copy of a normative document.
4. Every normative document must have a stable repository path, a Canonical ID, a version, a status, and a registry entry.
5. The master archive is an index/compilation aid. It does not replace standalone normative documents.

## 3. Required document metadata

Every normative document must begin with:
- Canonical ID;
- exact title;
- document version;
- lifecycle status (Draft, Proposed, Accepted, Superseded, or Retired);
- source/provenance note for reconstructed or migrated material;
- last updated date;
- normative scope and explicit relationships to parent, child, and dependent documents.

A document may not claim `Implemented`, `Tested`, or `Verified` without repository evidence and/or identified test evidence.

## 4. Source and loss statuses

Keep source verification separate from design and implementation status.

| Source status | Meaning |
|---|---|
| Verified Original | Complete original located and provenance/version checked |
| Partial | Some original content survives, but the complete source is unavailable |
| Summary Only | Only summaries or extracted notes survive |
| Lost — Owner Declared | Project owner has explicitly instructed that the unavailable original be treated as lost |
| Unverified | Evidence has not yet been sufficiently checked |
| Superseded | A newer document explicitly replaces this source; retain the historical record |

`Lost — Owner Declared` is an operational classification, not a claim that every possible backup or external copy has been exhaustively disproven. Do not silently downgrade it to Unverified. If a genuine original is later recovered, preserve it as a recovered historical artifact and record the recovery; do not overwrite the new edition.

## 5. Creating a replacement or new edition

1. Never recreate an absent original and label it as the original.
2. Create a new edition with a new version number. If the Canonical ID continues the same document lineage, retain that ID and record the version transition; if scope/authority changes materially, create a new Canonical ID and link it to the predecessor.
3. Add a provenance statement: `New edition; not a recovered copy of the unavailable original.`
4. List the surviving evidence used (summaries, archive sections, accepted decisions, related specifications).
5. Revalidate every inherited decision. A summary is evidence of a recorded proposal/decision, not automatic proof of current acceptance.
6. Record unresolved questions, dependencies, conflicts, and supersession explicitly.
7. Update the Registry, History, Roadmap, and relevant cross-document links in the same change set.

## 6. Mandatory save and change workflow

For every substantive documentation change:
1. Read the current repository version and verify the target branch.
2. Edit the canonical Markdown source in the repository; do not rely on chat memory as the only persistence layer.
3. Update the registry metadata and cross-links where applicable.
4. Update History for accepted decisions, source loss/recovery, version changes, and supersession.
5. Update Roadmap for new work, dependencies, and completion state.
6. Run a consistency check: IDs, versions, links, status vocabulary, duplicate responsibilities, and references.
7. Commit the complete related change set on a working branch.
8. Verify the resulting branch head and re-fetch changed files to confirm persisted content.
9. Only then report the work as saved. Do not claim a change was saved if the repository write or verification failed.

## 7. Backups and release snapshots

- Keep Git history as the primary revision history.
- At each documentation milestone, create a tagged or otherwise immutable snapshot after review.
- Exported DOCX/PDF files must be generated from canonical Markdown where practical and must include matching version/date metadata.
- Maintain at least one independent backup of the repository outside the same Library/chat context. The owner is responsible for configuring the external backup destination; do not assume it exists.
- Never delete an older edition merely because a newer one exists.

## 8. Change control

- Accepted architectural decisions require explicit owner approval and an ADR/history entry.
- Draft and Proposed material must remain visibly non-normative.
- A document's existence, inclusion in an archive, or presence in a PR does not imply acceptance.
- Changes to normative contracts require review of dependent documents and conformance tests where applicable.

## 9. Recovery procedure

When an artifact is missing:
1. Search the canonical repository and its Git history first.
2. Check known project attachments and Library sources.
3. Record the exact search scope and evidence.
4. Apply the source status that matches the owner's instruction and evidence.
5. If unavailable, create a new edition under Section 5 rather than repeatedly searching indefinitely.
6. Update all tracking documents and add a recovery-prevention action if the incident exposed a process gap.

## 10. Current incident

The 2026-12-19 project-wide audit identified unavailable originals and summary-only materials. By explicit owner instruction, the affected originals listed in the Source Verification Matrix are treated as `Lost — Owner Declared`. Replacement editions will be authored from surviving evidence, with provenance and validation recorded. This policy itself is stored in the canonical repository to prevent the procedure from depending on chat memory.
