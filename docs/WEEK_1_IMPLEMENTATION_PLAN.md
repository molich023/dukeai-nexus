# DukeAI Nexus — Week 1 Implementation Plan

**Version:** 0.1  
**Date:** 21 December 2026  
**Repository:** `molich023/dukeai-nexus`  
**Branch:** `main`  
**Implementation status:** Proposed — awaiting review  
**Scope:** Security restoration and Evidence Intelligence foundation

---

## 1. Week 1 objective

Restore and verify the approved-root filesystem boundary, then introduce the first versioned C++ evidence-model foundation.

The implementation must preserve the existing C++17 document-ingestion and retrieval functionality. The new evidence architecture must be additive, not a replacement of the legacy metadata system.

### Workstream priorities

**Priority 1 — Filesystem security restoration**

- Introduce an approved-root path policy.
- Enforce it for both document and metadata paths.
- Reject directory traversal, external paths and escaping symlinks.
- Add automated tests.
- Verify that rejected inputs cannot alter the retriever.

**Priority 2 — Evidence model foundation**

- Introduce C++ structures corresponding to the version 0.2 evidence specification.
- Implement strict JSON loading.
- Implement initial evidence validation.
- Introduce an in-memory evidence repository.
- Preserve the existing `DocumentMetadata` and `DocumentMetadataLoader` interfaces.

### Explicitly excluded from Week 1

- Natural-language generation or translation.
- DFT or other scientific simulation engines.
- Physical laboratory experimentation.
- A trained scientific energy-based model.
- Python and Rust integration.
- Autonomous experimentation.
- Persistent evidence databases.
- Production security certification.

These remain future milestones.

---

# 2. Exact file-by-file changes

## Workstream A — Approved-root security

### A1. NEW: `include/dukeai/approved_root.hpp`

Purpose: Define the approved filesystem boundary.

Proposed interface:

```cpp
#pragma once

#include <filesystem>

namespace dukeai {

class ApprovedRoot {
public:
    explicit ApprovedRoot(
        const std::filesystem::path& root_directory);

    std::filesystem::path resolve_regular_file(
        const std::filesystem::path& requested_path) const;

    const std::filesystem::path& canonical_root() const;

private:
    std::filesystem::path canonical_root_;
};

} // namespace dukeai
```

Requirements:

- Store the canonical approved directory.
- Reject a missing root.
- Reject a root that is not a directory.
- Resolve requested paths before checking containment.
- Use component-wise containment checks.
- Reject paths outside the approved directory.
- Reject non-regular files.
- Resolve symlinks before checking containment.
- Handle filesystem errors without silently accepting the path.

Do not use string-prefix comparison for path containment.

### A2. NEW: `src/security/approved_root.cpp`

Purpose: Implement the filesystem boundary.

Implementation requirements:

1. Canonicalize the approved root.
2. Confirm that the root exists and is a directory.
3. Canonicalize each requested input path.
4. Check that the resolved path is inside the canonical root.
5. Check that the resolved path is a regular file.
6. Return the resolved canonical path.

The containment algorithm must compare filesystem path components, not string prefixes.

Security limitation to document: canonical-path checking alone does not eliminate every time-of-check-to-time-of-use race. Descriptor-relative opening with suitable symlink protections is a future hardening task.

### A3. MODIFY: `include/dukeai/document_ingestion.hpp`

Add the approved-root dependency.

Proposed interface:

```cpp
#pragma once

#include "dukeai/approved_root.hpp"
#include "dukeai/document_loader.hpp"
#include "dukeai/document_metadata_loader.hpp"
#include "dukeai/retriever.hpp"

#include <filesystem>

namespace dukeai {

class DocumentIngestion {
public:
    DocumentIngestion(
        const DocumentLoader& document_loader,
        const DocumentMetadataLoader& metadata_loader,
        ApprovedRoot approved_root);

    void ingest(
        const std::filesystem::path& text_file,
        const std::filesystem::path& metadata_file,
        Retriever& retriever) const;

private:
    const DocumentLoader& document_loader_;
    const DocumentMetadataLoader& metadata_loader_;
    ApprovedRoot approved_root_;
};

} // namespace dukeai
```

The approved-root object is stored by value to avoid a dangling reference if the caller's temporary object goes out of scope.

### A4. MODIFY: `src/documents/document_ingestion.cpp`

Implement this exact processing order:

1. Resolve the document path against the approved root.
2. Resolve the metadata path against the approved root.
3. Do not read either file until both path checks have succeeded.
4. Load metadata.
5. Validate metadata.
6. Load the document using the validated metadata identity.
7. Add the document to the retriever.
8. Preserve existing duplicate-source and provenance protections.

Use the canonical paths returned by `ApprovedRoot`.

Rejected paths must not modify the retriever.

### A5. MODIFY: `src/demo/main.cpp`

Update demo construction to configure the approved directory.

Conceptual usage:

```cpp
dukeai::ApprovedRoot approved_root(data_dir);

dukeai::DocumentIngestion ingestion(
    document_loader,
    metadata_loader,
    approved_root);
```

The demo must continue to ingest the existing English and Kiswahili sample documents.

The demo should not accept arbitrary external document or metadata paths outside its configured data directory.

### A6. MODIFY: `tests/test_document_ingestion.cpp`

Extend existing tests without removing the current successful-ingestion, malformed-metadata, missing-file and duplicate-ingestion tests.

Add the filesystem-boundary tests listed in Section 4.

### A7. NEW: `tests/test_approved_root.cpp`

Purpose: Test the path-policy component independently from document ingestion.

Test:

- Valid root directory.
- Missing root directory.
- Root path that is a regular file.
- Valid in-root file.
- External file.
- Relative traversal.
- Similar-prefix sibling directory.
- Missing file.
- Directory supplied as an input file.
- Symlink resolving inside the root.
- Symlink resolving outside the root.

Symlink tests must explicitly report unsupported or skipped platform cases. A skipped test must not be reported as a passing symlink test.

---

## Workstream B — Evidence Intelligence foundation

The new evidence model must remain independent of the legacy document metadata model.

### B1. NEW: `include/dukeai/evidence_record.hpp`

Purpose: Define the version 0.2 evidence model.

Use structured types rather than a single untyped JSON object.

Required structures:

- `EvidenceRecord`
- `EvidenceIdentity`
- `EvidenceContext`
- `EvidenceProvenance`
- `EvidenceConditions`
- `EvidenceEnvironment`
- `PhysicalQuantity`
- `EvidenceInput`
- `EvidenceEquipment`
- `EvidenceSample`
- `EvidenceMethod`
- `EvidenceOutcome`
- `EvidenceMeasurement`
- `EvidenceUncertainty`
- `ComputationalEvidence`
- `ExperimentalEvidence`
- `EvidenceRelationships`
- `EvidencePermissions`
- `EvidenceQuality`

Required enum groups:

**Evidence type**
- `experimental`
- `computational`
- `observational`
- Other values only if explicitly defined in the approved schema.

**Outcome classification**
- `successful`
- `failed`
- `inconclusive`

**Condition status**
- `measured`
- `assumed`
- `unknown`
- `not_applicable`

**Computational convergence**
- `not_applicable`
- `not_run`
- `converged`
- `not_converged`
- `failed`
- `unknown`

**Comparison status**
- `not_evaluated`
- `requires_review`
- `comparable`
- `not_comparable`
- `inconclusive`

**Rights state**
- `VERIFIED`
- `UNVERIFIED`
- `RESTRICTED`
- `PROHIBITED`

**Review status and quality classification**

Use the exact permitted values defined in the version 0.2 specification and examples. Do not introduce additional values without updating the specification first.

Type rules:

- IDs and descriptive text: `std::string`.
- Optional values: `std::optional<T>`.
- Repeated data: `std::vector<T>`.
- Physical measurements: a structured quantity containing value, unit and status.
- Permission and status fields: strongly typed enums.
- Computational parameters: a defined JsonCpp value representation.

Unknown values must remain unknown. Never convert an unknown measurement into zero.

### B2. NEW: `include/dukeai/evidence_loader.hpp`

Proposed interface:

```cpp
#pragma once

#include "dukeai/evidence_record.hpp"

#include <filesystem>

namespace dukeai {

class EvidenceLoader {
public:
    EvidenceRecord load_json_file(
        const std::filesystem::path& file_path) const;
};

} // namespace dukeai
```

### B3. NEW: `src/evidence/evidence_loader.cpp`

Responsibilities:

- Parse versioned JSON.
- Support schema version 0.2.
- Reject malformed JSON.
- Reject duplicate keys.
- Reject unknown fields where strict validation is required.
- Validate JSON types before conversion.
- Preserve explicit `null` values.
- Reject unsupported schema versions.
- Enforce a maximum evidence-file size.
- Map nested JSON structures into the C++ evidence structures.

Use JsonCpp, consistent with the existing project dependency.

Do not modify `DocumentMetadataLoader` to accept the evidence schema.

### B4. NEW: `include/dukeai/evidence_validator.hpp`

Proposed interface:

```cpp
#pragma once

#include "dukeai/evidence_record.hpp"

#include <string>
#include <vector>

namespace dukeai {

struct ValidationIssue {
    std::string field_path;
    std::string code;
    std::string message;
};

struct ValidationResult {
    bool valid = false;
    std::vector<ValidationIssue> issues;
};

class EvidenceValidator {
public:
    ValidationResult validate(
        const EvidenceRecord& record) const;
};

} // namespace dukeai
```

### B5. NEW: `src/evidence/evidence_validator.cpp`

Initial validation responsibilities:

- Required fields.
- Supported schema version.
- Valid enum values.
- Condition value/status consistency.
- Measurement value and unit validation.
- Computational status consistency.
- Experimental status consistency.
- Relationship reference validation.
- Permission-state consistency.
- Evidence identity validation.
- Missing context reporting.

The validator must not invent missing experimental conditions or repair scientific records silently.

A failed or inconclusive result must remain a valid evidence classification when its record structure is valid.

### B6. NEW: `include/dukeai/evidence_repository.hpp`

Proposed interface:

```cpp
#pragma once

#include "dukeai/evidence_record.hpp"

#include <cstddef>
#include <string>
#include <unordered_map>

namespace dukeai {

class EvidenceRepository {
public:
    void add(const EvidenceRecord& record);

    const EvidenceRecord* find_by_id(
        const std::string& record_id) const;

    std::size_t size() const;

private:
    std::unordered_map<std::string, EvidenceRecord> records_;
};

} // namespace dukeai
```

### B7. NEW: `src/evidence/evidence_repository.cpp`

Responsibilities:

- Store evidence records in memory.
- Reject duplicate record IDs.
- Retrieve records by ID.
- Preserve the original record values.
- Avoid modifying the repository when insertion fails.

Persistence is excluded from Week 1.

---

# 3. Existing files to preserve

The following files should remain compatible.

| Existing file | Week 1 treatment |
|---|---|
| `include/dukeai/document_metadata.hpp` | Preserve legacy metadata model |
| `src/metadata/document_metadata.cpp` | Preserve existing validation |
| `include/dukeai/document_metadata_loader.hpp` | Preserve interface |
| `src/metadata/document_metadata_loader.cpp` | Preserve legacy JSON parser |
| `include/dukeai/document_loader.hpp` | Preserve loader interface |
| `src/documents/document_loader.cpp` | Preserve bounded text-file loading |
| `include/dukeai/retriever.hpp` | Preserve retrieval interface |
| `src/retrieval/retriever.cpp` | Preserve lexical retrieval behaviour |
| `include/dukeai/energy_ranker.hpp` | Preserve current ranker |
| `src/ebm/energy_ranker.cpp` | Preserve current ranking implementation |

The new evidence model must not be confused with the existing `DocumentMetadata` model.

The two models serve different purposes:

- Document metadata identifies and governs source documents.
- Evidence records describe scientific or observational claims, conditions, measurements, outcomes and relationships.

One source document may support several evidence records.

---

# 4. Test plan and expected outcomes

## 4.1 Approved-root tests

| Test case | Expected result |
|---|---|
| Valid document inside approved root | Accept |
| Valid metadata inside approved root | Accept |
| Both files inside root | Accept |
| External document path | Reject |
| External metadata path | Reject |
| Document traversal using `../` | Reject |
| Metadata traversal using `../` | Reject |
| External absolute path | Reject |
| Escaping document symlink | Reject |
| Escaping metadata symlink | Reject |
| In-root symlink | Accept if supported |
| Missing approved root | Reject |
| Root is a regular file | Reject |
| Input is a directory | Reject |
| Similar-prefix sibling directory | Reject |
| Invalid document and valid metadata | Reject without reading either |
| Valid document and invalid metadata path | Reject without reading either |
| Rejected input changes retriever index | Must not happen |
| Valid ingestion after rejected attempt | Still works |

## 4.2 Evidence loader tests

File: `tests/test_evidence_loader.cpp`

Required cases:

1. Valid version 0.2 evidence record.
2. Malformed JSON.
3. Duplicate JSON keys.
4. Unknown fields.
5. Missing required fields.
6. Wrong JSON types.
7. Unsupported schema version.
8. Explicit null values.
9. Oversized evidence file.
10. Invalid timestamp/date representation.
11. Invalid nested arrays and objects.
12. Blank identifiers.

## 4.3 Evidence validator tests

File: `tests/test_evidence_validator.cpp`

Required cases:

1. Valid experimental record.
2. Valid failed experimental record.
3. Valid inconclusive experimental record.
4. Valid computational record.
5. Valid prediction-to-experiment relationship.
6. All six convergence statuses.
7. All condition statuses.
8. All comparison statuses.
9. Invalid physical measurement.
10. Unknown value remains unknown.
11. Missing context is reported.
12. Negative outcome is preserved.
13. Uncertainty information is preserved.
14. Valid permission-state combinations.
15. Invalid permission-state combinations.
16. Invalid relationship reference.
17. Duplicate evidence ID.

## 4.4 Evidence repository tests

File: `tests/test_evidence_repository.cpp`

Required cases:

1. Add valid record.
2. Find record by ID.
3. Reject duplicate ID.
4. Preserve record values.
5. Reject invalid insertion according to the agreed repository contract.
6. Confirm failed insertion does not alter existing records.

---

# 5. Build-system changes

### MODIFY: `CMakeLists.txt`

Add the new source files:

- `src/security/approved_root.cpp`
- `src/evidence/evidence_loader.cpp`
- `src/evidence/evidence_validator.cpp`
- `src/evidence/evidence_repository.cpp`

Add the relevant test targets:

- `dukeai_approved_root_tests`
- `dukeai_evidence_loader_tests`
- `dukeai_evidence_validator_tests`
- `dukeai_evidence_repository_tests`

Register them with CTest.

Preserve all existing eight test registrations.

Do not remove, rename or weaken existing tests merely to obtain a passing build.

---

# 6. Documentation updates

These documentation changes should happen only after implementation and testing.

### MODIFY: `docs/SECURITY_TEST_EVIDENCE.md`

Update the evidence to reflect the actual checked-in implementation.

Include:

- Approved-root interface.
- Actual files changed.
- Exact build environment.
- Actual test results.
- Symlink test support or skips.
- Remaining TOCTOU limitation.
- Date of the new verification.

Do not copy the historical 29-check result into the new evidence unless the new test execution actually produces that result.

### MODIFY: `docs/ARCHITECTURE.md`

Add the approved-root security component and the new evidence module.

Clearly distinguish implemented components from proposed future components.

### MODIFY: `docs/TESTING.md`

Document the new test targets and reproduction commands.

### MODIFY: `README.md`

Only update the architecture overview if the new modules are implemented and verified. Do not advertise unfinished capabilities.

---

# 7. Seven-day implementation schedule

## Day 1 — Security boundary

- Create `approved_root.hpp`.
- Create `approved_root.cpp`.
- Implement canonical path containment.
- Add independent path tests.

**Checkpoint:** Approved-root tests pass.

## Day 2 — Ingestion integration

- Update `document_ingestion.hpp`.
- Update `document_ingestion.cpp`.
- Update `src/demo/main.cpp`.
- Extend ingestion tests.

**Checkpoint:** Existing ingestion behaviour remains functional, and external paths are rejected.

## Day 3 — Security verification

- Build the project.
- Run the full CTest suite.
- Run the direct ingestion tests.
- Verify the demo.
- Inspect the final source diff.

**Checkpoint:** Security restoration is verified on the tested platform.

## Day 4 — Evidence data structures

- Create `evidence_record.hpp`.
- Define nested structures and enums.
- Review every field against the version 0.2 JSON specification.

**Checkpoint:** No required schema section is missing from the C++ model.

## Day 5 — Evidence loader

- Create `evidence_loader.hpp`.
- Implement `evidence_loader.cpp`.
- Add parser tests.

**Checkpoint:** Valid version 0.2 fixtures parse, invalid fixtures are rejected.

## Day 6 — Evidence validator and repository

- Create validator interfaces and implementation.
- Create repository interfaces and implementation.
- Add their tests.

**Checkpoint:** Validation and in-memory storage tests pass.

## Day 7 — Regression and documentation

- Run all existing and new tests.
- Run the English/Kiswahili retrieval demo.
- Inspect compatibility.
- Update security and architecture documentation only after verification.
- Record any incomplete items as outstanding work.

**Checkpoint:** Week 1 acceptance review.

---

# 8. Week 1 acceptance criteria

Week 1 is complete only when all applicable criteria below are satisfied.

### Security

- [ ] Approved root is explicitly configured.
- [ ] Both document and metadata paths are checked before either file is read.
- [ ] External paths are rejected.
- [ ] Traversal paths are rejected.
- [ ] Escaping symlinks are rejected where symlink testing is supported.
- [ ] Similar-prefix sibling paths are rejected.
- [ ] Rejected ingestion leaves the retriever unchanged.
- [ ] Existing valid ingestion still works.
- [ ] Remaining filesystem race limitations are documented.

### Evidence model

- [ ] C++ structures represent every required version 0.2 schema section.
- [ ] Enums match the specification.
- [ ] Unknown values remain unknown.
- [ ] The loader rejects malformed and unsupported records.
- [ ] The validator preserves failed and inconclusive outcomes.
- [ ] Permissions remain independent.
- [ ] The repository rejects duplicate IDs.
- [ ] Legacy document metadata continues to work.

### Regression

- [ ] Existing CTest targets pass.
- [ ] New security tests pass.
- [ ] New evidence tests pass.
- [ ] English/Kiswahili retrieval demonstration succeeds.
- [ ] No existing tests have been removed or weakened.
- [ ] No unsupported scientific capability is advertised.

### Documentation

- [ ] Security evidence reflects the actual source and test results.
- [ ] Architecture documentation distinguishes implemented and proposed components.
- [ ] Testing instructions are updated.
- [ ] No unverified security claims remain.

---

# 9. GitHub updating and change-control procedure

Because the repository is being updated manually, use this sequence:

1. Review the proposed file content before replacing anything.
2. Create new files using the exact paths above.
3. Update existing files individually.
4. Save the changes.
5. Fetch the saved files for validation.
6. Validate headers and source compatibility.
7. Build and run tests in Termux or Linux.
8. Report actual results before updating the security evidence document.

Do not update several dependent files in a single unverified batch.

For each implementation file, the delivery should contain:

- Exact GitHub path.
- Whether it is a new or replacement file.
- Complete file content.
- Purpose and dependencies.
- Test cases affected.
- Expected acceptance result.

No commit, push, branch creation, deployment or other repository mutation should be performed by an assistant without your separate explicit approval.

---

# 10. Week 1 completion report template

At the end of the week, record:

| Item | Result |
|---|---|
| Approved-root implementation | Pending |
| Security tests | Pending |
| Existing regression tests | Pending |
| Evidence structures | Pending |
| Evidence parser | Pending |
| Evidence validator | Pending |
| Evidence repository | Pending |
| Demo regression | Pending |
| Documentation update | Pending |
| Outstanding issues | Pending |

Use `PASS`, `FAIL`, `NOT RUN` or `BLOCKED` for actual results. Do not use `PASS` merely because code has been written.

---

# 11. Week 1 exit decision

The intended result is a more secure and extensible C++ foundation:

- Existing document retrieval remains intact.
- Filesystem access is confined to an explicitly approved root, subject to documented platform and race limitations.
- Version 0.2 evidence records have a corresponding C++ data model.
- Evidence parsing and validation are independently testable.
- Future reasoning, evaluation and learning components have a clean foundation.

**Week 1 is not a scientific AI breakthrough milestone.** It is a foundational engineering milestone that prepares DukeAI Nexus to handle richer evidence responsibly and consistently.

**Our Languages. Our Heritage. Our Future.**
