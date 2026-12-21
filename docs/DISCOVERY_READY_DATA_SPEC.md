# DukeAI Nexus — Discovery-Ready Data Specification

**Document:** `DISCOVERY_READY_DATA_SPEC.md`  
**Specification version:** 0.2  
**Status:** Proposed — pending final review and approval  

**Project:** DukeAI Nexus  
**Core language:** C++17  
**Optional integrations:** Python and Rust  
**Data format:** JSON  
**Architecture:** Offline-first

---

## 1. Purpose

This specification defines how DukeAI Nexus records, validates, stores and retrieves scientific evidence.

The objective is to prevent the system from learning isolated results without understanding the conditions, methods, assumptions and uncertainties surrounding those results.

A scientific result must not be treated as an independent fact without its supporting context.

For example, recording that a material was produced successfully is insufficient.

The system should also understand:

- What material or substance was investigated?
- What was the research objective?
- Which ingredients, elements or components were involved?
- What quantities and ratios were used?
- Which equipment was used?
- What temperature and pressure were maintained?
- How long did the process take?
- What environmental conditions existed?
- Which procedure was followed?
- What was measured?
- How reliable was the measurement?
- What failed in previous attempts?
- Was the result experimentally observed or computationally predicted?
- Can the result be independently reproduced?

The principle is simple:

**A recipe without its conditions, context and evidence is incomplete scientific knowledge.**

## 2. Design principles

The evidence system must follow these principles:

1. Preserve original evidence wherever legally permitted.
2. Never invent missing scientific information.
3. Distinguish observations from interpretations.
4. Distinguish computational predictions from physical experiments.
5. Preserve failed, negative and inconclusive outcomes.
6. Record uncertainty and measurement noise.
7. Preserve the provenance of every source.
8. Keep scientific quality separate from data-use permissions.
9. Support offline operation.
10. Use versioned, machine-readable records.
11. Make evidence traceable to its source and processing history.
12. Allow new scientific domains without redesigning the entire system.

## 3. Evidence record structure

Every scientific evidence record must contain the following top-level sections:

| Section | Purpose |
|---|---|
| `identity` | Unique record identification |
| `context` | Research question and decision context |
| `provenance` | Origin and source history |
| `conditions` | Experimental or computational conditions |
| `method` | Procedure or calculation method |
| `outcome` | Positive, negative or inconclusive result |
| `measurements` | Observations and measured values |
| `uncertainty` | Noise, error and confidence information |
| `computational` | Simulation or model information |
| `experimental` | Actual physical experiment information |
| `relationships` | Links between predictions and observations |
| `permissions` | Data-use rights |
| `quality` | Evidence completeness and review status |

Some sections may be unavailable for particular evidence types. Missing information must be explicitly represented and must not be silently fabricated.

## 4. Proposed JSON evidence record

The following is the initial reference structure.

```json
{
  "schema_version": "0.2",
  "record_id": "DAN-EVIDENCE-000001",

  "identity": {
    "title": "Example scientific investigation",
    "domain": "materials_science",
    "evidence_type": "experimental",
    "created_at": "2026-12-20T10:00:00Z",
    "record_status": "under_review"
  },

  "context": {
    "research_question": "What conditions influence the investigated material?",
    "objective": "Evaluate material properties under documented conditions",
    "decision_context": "Scientific research and comparison",
    "hypothesis": "A proposed relationship to be tested",
    "assumptions": [],
    "constraints": [],
    "intended_use": "research",
    "alternatives_considered": []
  },

  "provenance": {
    "source_id": "SOURCE-000001",
    "source_type": "original_research",
    "source_title": "Example research record",
    "creator": "Research team",
    "publisher": null,
    "doi": null,
    "source_uri": null,
    "publication_date": null,
    "acquisition_date": "2026-12-20",
    "original_file_checksum": null,
    "processing_history": []
  },

  "conditions": {
    "environment": {
      "temperature": {
        "value": null,
        "unit": "K",
        "status": "unknown"
      },
      "pressure": {
        "value": null,
        "unit": "Pa",
        "status": "unknown"
      },
      "atmosphere": null,
      "humidity": null,
      "location": null
    },

    "inputs": [],
    "equipment": [],
    "sample": {
      "composition": null,
      "preparation": null,
      "initial_state": null
    },

    "duration": {
      "value": null,
      "unit": "s",
      "status": "unknown"
    },

    "boundary_conditions": [],
    "initial_conditions": [],
    "other_conditions": []
  },

  "method": {
    "method_name": null,
    "protocol_id": null,
    "protocol_version": null,
    "steps": [],
    "software": [],
    "instrumentation": [],
    "deviations": []
  },

  "outcome": {
    "classification": "inconclusive",
    "summary": "No verified outcome has been entered.",
    "observations": [],
    "failure_reasons": [],
    "suspected_causes": [],
    "limitations": []
  },

  "measurements": [],

  "uncertainty": {
    "measurement_uncertainty": [],
    "instrument_resolution": [],
    "repeatability": null,
    "variance": null,
    "confidence_intervals": [],
    "noise_sources": [],
    "missing_data": [],
    "known_biases": [],
    "uncertainty_notes": []
  },

  "computational": {
    "performed": false,
    "engine": null,
    "engine_version": null,
    "model": null,
    "model_version": null,
    "method": null,
    "parameters": {},
    "input_checksum": null,
    "output_checksum": null,
    "convergence_status": "not_applicable",
    "predictions": []
  },

  "experimental": {
    "performed": false,
    "laboratory_id": null,
    "protocol_id": null,
    "equipment_ids": [],
    "calibration_records": [],
    "raw_data_references": [],
    "repeat_count": null,
    "verification_status": "not_applicable"
  },

  "relationships": {
    "parent_record_ids": [],
    "prediction_record_ids": [],
    "experimental_record_ids": [],
    "related_failure_ids": [],
    "replication_record_ids": []
  },

  "permissions": {
    "local_access": "UNVERIFIED",
    "local_processing": "UNVERIFIED",
    "redistribution": "UNVERIFIED",
    "modification_translation": "UNVERIFIED",
    "commercial_use": "UNVERIFIED",
    "model_training": "UNVERIFIED",
    "rights_evidence_reference": null,
    "review_notes": null
  },

  "quality": {
    "classification": "context_insufficient",
    "review_status": "pending",
    "missing_required_fields": [],
    "validation_errors": [],
    "reviewer": null,
    "review_date": null
  }
}
```

**Important:** This is a reference example, not a claim that the full schema or validator already exists in the repository.

## 5. Evidence classifications

### 5.1 Evidence type

The system must distinguish:

- `experimental` — evidence derived from an actual physical experiment.
- `computational` — evidence produced by simulation or calculation.
- `observational` — evidence derived from recorded observations.
- `theoretical` — evidence based on a theoretical derivation or framework.
- `literature` — evidence extracted from a research publication.
- `derived` — evidence produced through documented processing of other evidence.

These classifications must not be treated as interchangeable.

### 5.2 Outcome classification

Allowed initial values:

- `successful`
- `failed`
- `negative_result`
- `inconclusive`
- `partially_successful`
- `not_evaluated`

A failed experiment must remain part of the evidence record.

The system must not remove failed experiments simply because they do not support the original hypothesis.

### 5.3 Evidence quality classification

Use:

- `discovery_ready`
- `partial_context`
- `context_insufficient`
- `under_review`

Interpretation:

**DISCOVERY_READY**

The record contains sufficient documented context for its declared scientific use and has passed the applicable review.

**PARTIAL_CONTEXT**

Some useful evidence exists, but one or more contextual fields are missing.

**CONTEXT_INSUFFICIENT**

The record cannot support the intended scientific interpretation or training use.

**UNDER_REVIEW**

The record is awaiting scientific, provenance or rights assessment.

These labels do not establish that a scientific conclusion is correct.

### 5.4 Record and review status definitions

The following initial values are proposed for consistent status handling.

**Identity record status**

- `draft` — Record is being prepared.
- `under_review` — Record is awaiting review.
- `accepted` — Record passed the applicable admission review.
- `rejected` — Record failed the admission review.
- `synthetic_test` — Fictional record created exclusively for software testing.

**Experimental verification status**

- `not_applicable` — No physical experiment applies to this record.
- `not_verified` — An experiment is recorded but independent verification has not been established.
- `independently_verified` — Independent verification has been documented.
- `synthetic_only` — The example represents fictional experimental data and is not a real experiment.

**Quality review status**

- `pending` — Awaiting review.
- `synthetic_test` — Synthetic test fixture, not a real scientific submission.
- `reviewed` — Review has been completed.
- `approved` — Approved for the explicitly stated intended use.
- `rejected` — Not approved for the intended use.

These status fields have different purposes and must not be treated as interchangeable.

In particular, `synthetic_test` does not mean that an actual physical experiment occurred.

The existing evidence quality classifications remain:

- `discovery_ready`
- `partial_context`
- `context_insufficient`
- `under_review`

Scientific quality status must never override data-use restrictions.

## 6. Recording physical conditions

Physical conditions must be recorded using values and units.

Examples include:

- Temperature: K or °C.
- Pressure: Pa, kPa or bar.
- Mass: kg or g.
- Volume: m³, L or mL.
- Time: seconds, minutes or hours.
- Concentration: explicitly identified unit.
- Energy: J or eV.
- Distance: m, nm or Å.

The system must not assume that two values are comparable simply because their numeric values match.

Units must be preserved and validated.

### 6.1 Unknown values

Unknown values must be distinguishable from measured zero.

For example:

```json
{
  "value": null,
  "unit": "K",
  "status": "unknown"
}
```

A measured zero must be represented as a numeric zero with an appropriate measurement status.

Do not convert missing temperature into zero degrees.

### 6.2 Condition value status definitions

Every recorded physical condition must include a status that explains how its value was obtained or why it is unavailable.

The following values are permitted:

- `measured` — Value obtained through an actual measurement using an identified method or instrument.
- `assumed` — Value adopted as an assumption rather than directly measured.
- `unknown` — Value is unavailable or has not been established.
- `not_applicable` — The condition does not apply to the particular evidence record.

**Validation rules:**

- A measured value must contain a valid numeric or appropriately typed measurement and its unit where applicable.
- An assumed value must be identified as an assumption in the record context or notes.
- An unknown value must not be silently replaced with zero or an estimated value.
- A not_applicable value must not be interpreted as a missing measurement.
- The validator must reject unsupported status values.
- Where a value is estimated rather than measured, the estimation method and uncertainty should be documented. It must not be labelled measured.

These statuses describe the origin or availability of a condition value. They must not be confused with evidence quality or experimental verification status.

### 6.3 Equipment and instruments

Where available, capture:

- Equipment identifier.
- Manufacturer and model.
- Instrument type.
- Calibration date.
- Calibration reference.
- Measurement resolution.
- Maintenance status.
- Measurement configuration.

Equipment information is important because two experiments using different instruments may have different measurement limitations.

## 7. Measurement and uncertainty model

Measurements must be represented independently of narrative descriptions.

Example:

```json
{
  "measurement_id": "MEAS-0001",
  "property": "temperature",
  "value": 298.15,
  "unit": "K",
  "uncertainty": {
    "value": 0.5,
    "unit": "K",
    "type": "instrument"
  },
  "method": "temperature_sensor",
  "timestamp": "2026-12-20T10:00:00Z",
  "replicate": 1,
  "raw_data_reference": null
}
```

Initial uncertainty types:

- `instrument`
- `statistical`
- `systematic`
- `environmental`
- `computational`
- `estimated`
- `unknown`

Uncertainty must not be discarded during preprocessing.

Where raw data can legally be retained, preserve it and link processed measurements to the original data.

## 8. Computational and experimental relationships

One of the most important requirements is the ability to compare what a model predicts with what an actual experiment measures.

Use one canonical nested comparison structure:

```json
{
  "schema_version": "0.2",
  "relationship_id": "DAN-REL-0001",
  "relationship_type": "prediction_vs_experiment",
  "prediction_record_id": "DAN-COMP-0001",
  "experimental_record_id": "DAN-EXP-0001",
  "comparison": {
    "property": "example_property",
    "predicted_value": 10.5,
    "measured_value": 9.8,
    "unit": "eV",
    "absolute_difference": 0.7,
    "comparison_status": "requires_review"
  },
  "analysis_reference": null,
  "limitations": []
}
```

This structure keeps the relationship metadata separate from both original evidence records.

The comparison must not overwrite the original prediction or experimental measurement.

The example above is illustrative and does not represent a real physical result.

The comparison engine must eventually account for:

- Compatible units.
- Different measurement conditions.
- Computational approximations.
- Uncertainty intervals.
- Instrument limitations.
- Convergence status.
- Sample differences.
- Experimental repeatability.

A difference between predicted and measured values must not automatically be classified as model failure. The reason must be investigated.

### 8.1 Comparison status definitions

Every prediction-to-experiment comparison must include a `comparison_status` field.

The following values are permitted:

- `not_evaluated` — A relationship exists, but comparison has not yet been performed.
- `requires_review` — A comparison has been attempted, but scientific interpretation or validation remains outstanding.
- `comparable` — The values have been assessed under sufficiently compatible conditions, units and methodological assumptions for the stated comparison.
- `not_comparable` — The values cannot validly be compared because of incompatible units, conditions, samples, methods or other documented limitations.
- `inconclusive` — A comparison was performed, but available evidence or uncertainty does not support a clear interpretation.

**Validation rules:**

- The comparison must preserve the original prediction and experimental measurement.
- Units must be compatible or converted using a documented method.
- Relevant differences in experimental and computational conditions must be recorded.
- Measurement and prediction uncertainty must be considered where available.
- A numerical difference alone must not automatically establish model failure.
- `comparable` does not mean that the prediction is scientifically correct.
- `not_comparable` must include an explanation of the incompatibility.
- `inconclusive` must identify the evidence limitations preventing a stronger conclusion.
- Unsupported comparison status values must be rejected.

The comparison status is an assessment of the relationship between two records, not an alteration of either record's original evidence classification.

### Computational convergence status definitions

Every computational evidence record must include a `convergence_status` value describing the convergence state of the calculation.

The following values are permitted:

- `not_applicable` — No computational calculation was performed.
- `not_run` — A calculation was performed, but convergence assessment was not attempted or completed.
- `converged` — The calculation met its documented convergence criteria.
- `not_converged` — The calculation did not meet its documented convergence criteria.
- `failed` — The computational process terminated unsuccessfully or encountered a documented execution failure.
- `unknown` — The convergence state cannot be established from the available records.

**Validation rules:**

1. A record with `computational.performed: false` must use `not_applicable`.
2. A record with `computational.performed: true` must not use `not_applicable`.
3. `converged` must be supported by recorded convergence criteria and available calculation diagnostics.
4. `not_converged` must preserve relevant convergence diagnostics where available.
5. `failed` must not be interpreted as a scientifically established negative result.
6. `unknown` must not be silently interpreted as `converged`.
7. The validator must reject unsupported convergence-status values.

Convergence is a computational quality indicator. It does not independently establish physical accuracy or experimental validity.

## 9. Physical constraints and scientific boundaries

The evidence schema must support future integration with a C++ `PhysicalConstraintEngine`.

Initial constraint categories:

1. Conservation of mass.
2. Conservation of energy.
3. Conservation of electric charge.
4. Dimensional consistency.
5. Stoichiometric consistency.
6. Boundary conditions.
7. Initial conditions.
8. Thermodynamic constraints.
9. Symmetry and invariance.
10. Domain-specific stability constraints.

Constraint classifications:

- `hard`
- `conditional`
- `empirical`

Every constraint must document its assumptions and applicable conditions.

The system must support these evaluation results:

- `satisfied`
- `violated`
- `unresolved`
- `not_applicable`

A violation under explicitly stated assumptions is not automatically proof that an outcome is universally impossible.

An unfamiliar result must not be rejected simply because it is absent from the training dataset.

## 10. Data rights and governance

Scientific completeness does not automatically grant permission to use data.

The evidence system must respect the existing `docs/DATA_GOVERNANCE.md` policy.

Keep these permissions independent:

| Permission | Meaning |
|---|---|
| `local_access` | Permission to access the material |
| `local_processing` | Permission to process it locally |
| `redistribution` | Permission to redistribute it |
| `modification_translation` | Permission to modify or translate it |
| `commercial_use` | Permission for commercial use |
| `model_training` | Permission to use it for model training |

### 10.1 Canonical rights-state representation

The system must use the following exact uppercase values for every permission:

- `VERIFIED`
- `UNVERIFIED`
- `RESTRICTED`
- `PROHIBITED`

These values must be case-sensitive and consistently validated.

| State | Meaning | Default handling |
|---|---|---|
| `VERIFIED` | Evidence supports the specific permission | Permit only that verified use |
| `UNVERIFIED` | Permission has not been established | Do not authorize the use |
| `RESTRICTED` | Permission exists only under documented conditions | Enforce the applicable restrictions |
| `PROHIBITED` | The use is expressly disallowed | Reject the use |

Each permission must be assessed independently.

For example, permission for local access does not automatically grant permission for model training, commercial use, translation or redistribution.

A `VERIFIED` value must be supported by an identifiable rights-evidence reference. The system must not automatically assign verified rights merely because a document is publicly accessible or was downloaded successfully.

The validator must reject unsupported rights-state values and must not silently convert lowercase values into uppercase values.

## 11. Proposed implementation interfaces

The following are proposed interfaces. They are not existing repository APIs and must be reconciled with the actual codebase before implementation.

### 11.1 EvidenceRecord

```cpp
struct EvidenceRecord {
    std::string schema_version;
    std::string record_id;

    Json::Value identity;
    Json::Value context;
    Json::Value provenance;
    Json::Value conditions;
    Json::Value method;
    Json::Value outcome;
    Json::Value measurements;
    Json::Value uncertainty;
    Json::Value computational;
    Json::Value experimental;
    Json::Value relationships;
    Json::Value permissions;
    Json::Value quality;
};
```

### 11.2 EvidenceValidator

Proposed responsibilities:

```cpp
class EvidenceValidator {
public:
    bool validate(
        const Json::Value& record,
        std::vector<std::string>& errors
    ) const;
};
```

Validation should include:

- Schema version.
- Required fields.
- Allowed enumerations.
- Data types.
- Numeric ranges where justified.
- Unit presence and consistency.
- Record identifier validity.
- Measurement structure.
- Outcome classification.
- Evidence type consistency.
- Provenance completeness.
- Permission values.
- Computational and experimental distinctions.

### 11.3 EvidenceRepository

Proposed responsibilities:

```cpp
class EvidenceRepository {
public:
    bool add(const Json::Value& record);

    bool get(
        const std::string& record_id,
        Json::Value& result
    ) const;
};
```

The initial implementation should support local, offline storage.

Storage design must also consider:

- File-size limits.
- Atomic writes.
- Duplicate identifiers.
- Checksum verification.
- Corrupted records.
- Path confinement.
- Safe handling of untrusted JSON.
- Access permissions.

These interfaces are starting points, not final approved class designs.

## 12. Python and Rust integration boundaries

### 12.1 Python

Potential responsibilities:

- Scientific data preparation.
- Machine-learning training.
- Model evaluation.
- DFT orchestration.
- Scientific result analysis.
- Benchmark generation.

Python outputs must conform to the evidence schema before being accepted by the C++ core.

### 12.2 Rust

Potential responsibilities:

- Secure data adapters.
- Memory-safe transformation.
- Process isolation.
- External tool communication.
- Future high-performance services.

Neither integration should be required for the initial C++ offline prototype to compile and run.

## 13. Initial testing requirements

The first Evidence Intelligence implementation must include tests for:

1. Valid evidence record acceptance.
2. Missing required field rejection.
3. Invalid record identifier rejection.
4. Unsupported schema version rejection.
5. Invalid outcome classification rejection.
6. Invalid evidence type rejection.
7. Missing units handling.
8. Invalid numeric values.
9. Unknown versus measured-zero distinction.
10. Negative outcome preservation.
11. Inconclusive outcome preservation.
12. Provenance preservation.
13. Rights state validation.
14. Prediction versus experiment distinction.
15. Oversized JSON rejection.
16. Malformed JSON rejection.
17. Duplicate record handling.
18. Safe file path handling.
19. Corrupted storage handling.
20. Consistent serialization and deserialization.

Tests must demonstrate that missing data cannot silently become a scientific conclusion.

## 14. Initial implementation tasks

### Phase A — Specification review

- Review this specification against the current metadata implementation.
- Identify reusable JsonCpp structures and validation functions.
- Identify fields that should be strongly typed rather than represented as generic JSON.
- Finalize schema versioning and compatibility rules.

### Phase B — Evidence record implementation

- Introduce the proposed evidence record structure.
- Add serialization and deserialization.
- Add required-field validation.
- Add enum validation.
- Add provenance and permissions validation.

### Phase C — Evidence storage

- Implement safe local storage.
- Preserve record identifiers and checksums.
- Apply existing approved-root security controls.
- Add storage failure tests.

### Phase D — Evidence quality

- Implement evidence completeness checks.
- Distinguish missing, unknown and not applicable.
- Preserve negative and inconclusive outcomes.
- Report validation findings without inventing missing information.

### Phase E — Integration

- Connect evidence records to existing document ingestion.
- Preserve source provenance.
- Establish a path for future computational and experimental records.
- Add regression tests for existing retrieval functionality.

## 15. Acceptance criteria

Milestone 1 and the initial Evidence Intelligence implementation will be considered successful when:

- A versioned evidence record can be created.
- Valid records can be serialized and read back.
- Invalid records are rejected safely.
- Unknown values remain distinguishable from measured zero.
- Negative and inconclusive results are preserved.
- Provenance is maintained.
- Rights permissions are independent of scientific quality.
- Computational and experimental records remain distinguishable.
- Measurement uncertainty is preserved.
- Existing C++ functionality remains operational.
- All new tests pass.
- Documentation accurately distinguishes implemented and proposed functionality.

## 16. Relationship to OWASP SAMM

The implementation must follow the project's planned OWASP SAMM v2 adoption.

The complete five-function mapping is:

- **Governance:** Strategy & Metrics; Policy & Compliance; Education & Guidance.
- **Design:** Threat Assessment; Security Requirements; Secure Architecture.
- **Implementation:** Secure Build; Secure Deployment; Defect Management.
- **Verification:** Architecture Assessment; Requirements-driven Testing; Security Testing.
- **Operations:** Incident Management; Environment Management; Operational Management.

For this specification, the most immediately relevant implementation controls include:

- **Secure Build:** Reproducible build configuration, dependency review and integrity checks.
- **Secure Deployment:** Controlled packaging and release procedures, secure configuration and protection of runtime assets.
- **Defect Management:** Recording, prioritizing, correcting and tracking software defects and security findings.

This is a planned application of SAMM, not a claim of certification or completed assessment.

## Final principle

DukeAI Nexus must preserve more than the final answer.

It must preserve the conditions under which the answer was obtained, the methods and instruments used, the evidence supporting it, the failures encountered, the uncertainty remaining and the boundaries of what can legitimately be concluded.

**Our goal is not to train an AI that merely memorizes scientific recipes. Our goal is to develop an evidence-grounded intelligence system that can investigate conditions, compare outcomes, recognize uncertainty, evaluate constraints and learn responsibly from both success and failure.**

---

**End of specification — Version 0.2**
