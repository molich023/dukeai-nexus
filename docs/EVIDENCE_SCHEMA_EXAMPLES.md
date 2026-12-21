# DukeAI Nexus — Evidence Schema Examples

**File:** `docs/EVIDENCE_SCHEMA_EXAMPLES.md`  
A. Version consistency

Update the document header:

Version: 0.2

Status: Proposed test fixtures — pending final specification approval

Change every occurrence of:

"schema_version": "0.1"

to:

"schema_version": "0.2"

This applies to all five evidence records and the separate comparison relationship record.

Update the final document reference from version 0.1 to version 0.2.

B. Comparison status

Keep the existing example:

"comparison_status": "requires_review"

It is now formally defined in Section 8.1 of DISCOVERY_READY_DATA_SPEC.md.

Do not change its meaning or automatically mark the comparison as comparable.

C. Synthetic evidence clarification

Retain the existing synthetic-data warning.

All examples must remain clearly identified as fictional project-created fixtures. Their VERIFIED permissions apply only to those project-created synthetic examples and must not be copied automatically to external research material.
**Purpose:** Demonstrate discovery-ready evidence records before C++ implementation.

> IMPORTANT: Every numerical value, sample, experiment, observation and prediction in this document is fictional. These examples are for software development and schema validation only. They are not scientific findings or experimentally verified results.

## 1. Purpose

This document provides four synthetic examples for testing the DukeAI Nexus Discovery-Ready Data Specification.

The examples cover:

1. Successful experimental outcome.
2. Failed experimental outcome.
3. Inconclusive experimental outcome.
4. Computational prediction linked to a separate experimental observation.

The examples test whether the system can preserve context, conditions, provenance, uncertainty, negative outcomes and computational–experimental relationships.

---

## 2. Example A — Successful experimental outcome

**Scenario:** A fictional laboratory records a successful preparation of a test material under controlled conditions.

**Evidence type:** Experimental  
**Outcome:** Successful

```json
{
  "schema_version": "0.1",
  "record_id": "DAN-EXP-SYN-001",

  "identity": {
    "title": "Synthetic successful material preparation",
    "domain": "materials_science",
    "evidence_type": "experimental",
    "record_status": "synthetic_test"
  },

  "context": {
    "research_question": "Can the fictional material be prepared under the specified conditions?",
    "objective": "Test a documented preparation procedure",
    "hypothesis": "The specified procedure will produce the target material",
    "assumptions": [
      "All fictional equipment operates within stated specifications"
    ],
    "intended_use": "schema_testing"
  },

  "provenance": {
    "source_type": "synthetic_project_fixture",
    "creator": "DukeAI Nexus test fixture",
    "source_uri": null,
    "original_file_checksum": null
  },

  "conditions": {
    "environment": {
      "temperature": {
        "value": 298.15,
        "unit": "K",
        "status": "measured"
      },
      "pressure": {
        "value": 101325,
        "unit": "Pa",
        "status": "measured"
      },
      "atmosphere": "fictional laboratory air"
    },

    "inputs": [
      {
        "name": "Synthetic component A",
        "quantity": 2.0,
        "unit": "g"
      },
      {
        "name": "Synthetic component B",
        "quantity": 1.0,
        "unit": "g"
      }
    ],

    "equipment": [
      {
        "equipment_id": "SYN-EQUIP-001",
        "type": "fictional temperature-controlled chamber"
      }
    ],

    "duration": {
      "value": 3600,
      "unit": "s",
      "status": "measured"
    }
  },

  "method": {
    "method_name": "Synthetic preparation protocol",
    "protocol_id": "SYN-PROT-001",
    "protocol_version": "1.0",
    "steps": [
      "Combine fictional components",
      "Apply the specified temperature",
      "Maintain the stated duration",
      "Record the resulting observation"
    ],
    "deviations": []
  },

  "outcome": {
    "classification": "successful",
    "summary": "The fictional target material was reported as obtained.",
    "observations": [
      "The expected fictional material identifier was recorded."
    ],
    "failure_reasons": [],
    "suspected_causes": [],
    "limitations": [
      "No independent replication is included."
    ]
  },

  "measurements": [
    {
      "measurement_id": "SYN-MEAS-001",
      "property": "example_property",
      "value": 12.5,
      "unit": "arbitrary_units",
      "uncertainty": {
        "value": 0.2,
        "unit": "arbitrary_units",
        "type": "instrument"
      },
      "replicate": 1
    }
  ],

  "uncertainty": {
    "noise_sources": [
      "Synthetic instrument measurement variation"
    ],
    "repeatability": null,
    "known_biases": [],
    "uncertainty_notes": [
      "Values are fictional and do not represent real instrument performance."
    ]
  },

  "computational": {
    "performed": false
  },

  "experimental": {
    "performed": true,
    "laboratory_id": "SYN-LAB-001",
    "equipment_ids": [
      "SYN-EQUIP-001"
    ],
    "repeat_count": 1,
    "verification_status": "synthetic_only"
  },

  "relationships": {
    "parent_record_ids": [],
    "prediction_record_ids": [],
    "experimental_record_ids": [],
    "related_failure_ids": [],
    "replication_record_ids": []
  },

  "permissions": {
    "local_access": "VERIFIED",
    "local_processing": "VERIFIED",
    "redistribution": "VERIFIED",
    "modification_translation": "VERIFIED",
    "commercial_use": "VERIFIED",
    "model_training": "VERIFIED",
    "rights_evidence_reference": "project_created_synthetic_fixture"
  },

  "quality": {
    "classification": "partial_context",
    "review_status": "synthetic_test",
    "missing_required_fields": [
      "independent replication"
    ],
    "validation_errors": []
  }
}
```

**What this example tests**

- Recording successful outcomes.
- Preserving equipment and experimental conditions.
- Storing measurements with uncertainty.
- Maintaining provenance.
- Recording limitations even when the outcome is successful.

A successful result does not automatically mean the experiment is reproducible.

---

## 3. Example B — Failed experimental outcome

**Scenario:** A fictional experiment does not produce the expected material.

**Evidence type:** Experimental  
**Outcome:** Failed

```json
{
  "schema_version": "0.1",
  "record_id": "DAN-EXP-SYN-002",

  "identity": {
    "title": "Synthetic failed material preparation",
    "domain": "materials_science",
    "evidence_type": "experimental",
    "record_status": "synthetic_test"
  },

  "context": {
    "research_question": "Does the fictional preparation procedure produce the expected material?",
    "objective": "Evaluate a proposed preparation method",
    "hypothesis": "The procedure will produce the target material",
    "assumptions": [],
    "intended_use": "schema_testing"
  },

  "provenance": {
    "source_type": "synthetic_project_fixture",
    "creator": "DukeAI Nexus test fixture"
  },

  "conditions": {
    "environment": {
      "temperature": {
        "value": 280.0,
        "unit": "K",
        "status": "measured"
      },
      "pressure": {
        "value": 101325,
        "unit": "Pa",
        "status": "measured"
      }
    },

    "inputs": [
      {
        "name": "Synthetic component A",
        "quantity": 2.0,
        "unit": "g"
      }
    ],

    "equipment": [
      {
        "equipment_id": "SYN-EQUIP-002",
        "type": "fictional preparation apparatus"
      }
    ],

    "duration": {
      "value": 1800,
      "unit": "s",
      "status": "measured"
    }
  },

  "method": {
    "method_name": "Synthetic preparation protocol",
    "protocol_id": "SYN-PROT-002",
    "protocol_version": "1.0",
    "steps": [
      "Prepare fictional sample",
      "Apply the specified conditions",
      "Record observations"
    ],
    "deviations": []
  },

  "outcome": {
    "classification": "failed",
    "summary": "The fictional target material was not observed.",
    "observations": [
      "The expected fictional output identifier was absent."
    ],
    "failure_reasons": [],
    "suspected_causes": [
      "The specified conditions may not have been suitable."
    ],
    "limitations": [
      "The cause of failure has not been independently established."
    ]
  },

  "measurements": [],

  "uncertainty": {
    "noise_sources": [
      "Unknown measurement variation"
    ],
    "known_biases": [],
    "uncertainty_notes": [
      "Insufficient measurements are available to identify the failure mechanism."
    ]
  },

  "computational": {
    "performed": false
  },

  "experimental": {
    "performed": true,
    "laboratory_id": "SYN-LAB-001",
    "equipment_ids": [
      "SYN-EQUIP-002"
    ],
    "repeat_count": 1,
    "verification_status": "synthetic_only"
  },

  "relationships": {
    "parent_record_ids": [],
    "prediction_record_ids": [],
    "experimental_record_ids": [],
    "related_failure_ids": [],
    "replication_record_ids": []
  },

  "permissions": {
    "local_access": "VERIFIED",
    "local_processing": "VERIFIED",
    "redistribution": "VERIFIED",
    "modification_translation": "VERIFIED",
    "commercial_use": "VERIFIED",
    "model_training": "VERIFIED",
    "rights_evidence_reference": "project_created_synthetic_fixture"
  },

  "quality": {
    "classification": "partial_context",
    "review_status": "synthetic_test",
    "missing_required_fields": [
      "failure mechanism",
      "independent replication"
    ],
    "validation_errors": []
  }
}
```

**What this example tests**

- Failed experiments are retained.
- Failure causes are not invented.
- Suspected explanations are distinguished from confirmed causes.
- A failed experiment is not automatically interpreted as proof of physical impossibility.

---

## 4. Example C — Inconclusive experimental outcome

**Scenario:** A fictional experiment produces measurements, but the available evidence is insufficient to determine whether the hypothesis is supported.

**Evidence type:** Experimental  
**Outcome:** Inconclusive

```json
{
  "schema_version": "0.1",
  "record_id": "DAN-EXP-SYN-003",

  "identity": {
    "title": "Synthetic inconclusive investigation",
    "domain": "materials_science",
    "evidence_type": "experimental",
    "record_status": "synthetic_test"
  },

  "context": {
    "research_question": "Does the fictional process produce a consistent material property?",
    "objective": "Evaluate repeatability",
    "hypothesis": "Repeated tests will produce comparable results",
    "assumptions": [],
    "intended_use": "schema_testing"
  },

  "provenance": {
    "source_type": "synthetic_project_fixture",
    "creator": "DukeAI Nexus test fixture"
  },

  "conditions": {
    "environment": {
      "temperature": {
        "value": 300.0,
        "unit": "K",
        "status": "measured"
      },
      "pressure": {
        "value": null,
        "unit": "Pa",
        "status": "unknown"
      }
    },

    "inputs": [],
    "equipment": [],
    "duration": {
      "value": null,
      "unit": "s",
      "status": "unknown"
    }
  },

  "method": {
    "method_name": "Synthetic repeatability investigation",
    "protocol_id": "SYN-PROT-003",
    "protocol_version": "1.0",
    "steps": [
      "Record fictional measurements",
      "Compare available observations"
    ],
    "deviations": [
      "Pressure and duration were not documented."
    ]
  },

  "outcome": {
    "classification": "inconclusive",
    "summary": "Available measurements do not establish a reliable conclusion.",
    "observations": [
      "The fictional measurements vary."
    ],
    "failure_reasons": [],
    "suspected_causes": [
      "Undocumented environmental conditions",
      "Possible measurement noise"
    ],
    "limitations": [
      "Insufficient contextual information",
      "Insufficient repeatability evidence"
    ]
  },

  "measurements": [
    {
      "measurement_id": "SYN-MEAS-003-A",
      "property": "example_property",
      "value": 10.1,
      "unit": "arbitrary_units",
      "uncertainty": {
        "value": null,
        "unit": "arbitrary_units",
        "type": "unknown"
      },
      "replicate": 1
    },
    {
      "measurement_id": "SYN-MEAS-003-B",
      "property": "example_property",
      "value": 11.4,
      "unit": "arbitrary_units",
      "uncertainty": {
        "value": null,
        "unit": "arbitrary_units",
        "type": "unknown"
      },
      "replicate": 2
    }
  ],

  "uncertainty": {
    "noise_sources": [
      "Possible instrument variation",
      "Unknown environmental effects"
    ],
    "repeatability": null,
    "variance": null,
    "known_biases": [],
    "uncertainty_notes": [
      "No uncertainty estimate is available."
    ]
  },

  "computational": {
    "performed": false
  },

  "experimental": {
    "performed": true,
    "laboratory_id": "SYN-LAB-001",
    "equipment_ids": [],
    "repeat_count": 2,
    "verification_status": "synthetic_only"
  },

  "relationships": {
    "parent_record_ids": [],
    "prediction_record_ids": [],
    "experimental_record_ids": [],
    "related_failure_ids": [],
    "replication_record_ids": []
  },

  "permissions": {
    "local_access": "VERIFIED",
    "local_processing": "VERIFIED",
    "redistribution": "VERIFIED",
    "modification_translation": "VERIFIED",
    "commercial_use": "VERIFIED",
    "model_training": "VERIFIED",
    "rights_evidence_reference": "project_created_synthetic_fixture"
  },

  "quality": {
    "classification": "context_insufficient",
    "review_status": "synthetic_test",
    "missing_required_fields": [
      "pressure",
      "duration",
      "measurement uncertainty",
      "instrument details"
    ],
    "validation_errors": []
  }
}
```

**What this example tests**

- Unknown values are preserved.
- Unknown values are not converted to zero.
- Measurements can exist without supporting a firm conclusion.
- The model should be allowed to respond that the evidence is insufficient.

---

## 5. Example D — Computational prediction linked to an experimental observation

**Scenario:** A fictional computational model predicts a value. A separate fictional laboratory record contains a measured value.

These records must remain separate, with an explicit relationship between them.

**Evidence type:** Computational prediction and experimental observation.

### Record D1 — Computational prediction

```json
{
  "schema_version": "0.1",
  "record_id": "DAN-COMP-SYN-004",

  "identity": {
    "title": "Synthetic computational prediction",
    "domain": "materials_science",
    "evidence_type": "computational",
    "record_status": "synthetic_test"
  },

  "context": {
    "research_question": "What value does the fictional computational model predict?",
    "objective": "Produce a test prediction",
    "hypothesis": "The model prediction can be compared with a later measurement",
    "intended_use": "schema_testing"
  },

  "provenance": {
    "source_type": "synthetic_project_fixture",
    "creator": "DukeAI Nexus test fixture"
  },

  "conditions": {
    "environment": {
      "temperature": {
        "value": 300.0,
        "unit": "K",
        "status": "assumed"
      }
    },
    "inputs": [],
    "equipment": [],
    "duration": {
      "value": null,
      "unit": "s",
      "status": "not_applicable"
    }
  },

  "method": {
    "method_name": "Synthetic computational calculation",
    "protocol_id": "SYN-CALC-001",
    "protocol_version": "1.0",
    "steps": [
      "Load fictional model parameters",
      "Run calculation",
      "Store predicted output"
    ]
  },

  "outcome": {
    "classification": "not_evaluated",
    "summary": "A fictional computational prediction was produced.",
    "observations": [],
    "failure_reasons": [],
    "suspected_causes": [],
    "limitations": [
      "No physical experiment is represented in this record."
    ]
  },

  "measurements": [],

  "uncertainty": {
    "noise_sources": [],
    "uncertainty_notes": [
      "The prediction uncertainty has not yet been characterized."
    ]
  },

  "computational": {
    "performed": true,
    "engine": "SyntheticCalculationEngine",
    "engine_version": "0.1",
    "model": "SyntheticModel",
    "model_version": "0.1",
    "method": "fictional calculation",
    "parameters": {
      "test_parameter": 1.0
    },
    "input_checksum": null,
    "output_checksum": null,
    "convergence_status": "converged",
    "predictions": [
      {
        "property": "example_property",
        "value": 10.5,
        "unit": "arbitrary_units"
      }
    ]
  },

  "experimental": {
    "performed": false,
    "verification_status": "not_applicable"
  },

  "relationships": {
    "parent_record_ids": [],
    "prediction_record_ids": [],
    "experimental_record_ids": [
      "DAN-EXP-SYN-005"
    ],
    "related_failure_ids": [],
    "replication_record_ids": []
  },

  "permissions": {
    "local_access": "VERIFIED",
    "local_processing": "VERIFIED",
    "redistribution": "VERIFIED",
    "modification_translation": "VERIFIED",
    "commercial_use": "VERIFIED",
    "model_training": "VERIFIED",
    "rights_evidence_reference": "project_created_synthetic_fixture"
  },

  "quality": {
    "classification": "partial_context",
    "review_status": "synthetic_test",
    "missing_required_fields": [
      "prediction uncertainty"
    ],
    "validation_errors": []
  }
}
```

### Record D2 — Experimental observation

```json
{
  "schema_version": "0.1",
  "record_id": "DAN-EXP-SYN-005",

  "identity": {
    "title": "Synthetic experimental observation",
    "domain": "materials_science",
    "evidence_type": "experimental",
    "record_status": "synthetic_test"
  },

  "context": {
    "research_question": "How does the measured value compare with the computational prediction?",
    "objective": "Record an independent synthetic measurement",
    "hypothesis": "The measured value can be compared with the prediction",
    "intended_use": "schema_testing"
  },

  "provenance": {
    "source_type": "synthetic_project_fixture",
    "creator": "DukeAI Nexus test fixture"
  },

  "conditions": {
    "environment": {
      "temperature": {
        "value": 300.0,
        "unit": "K",
        "status": "measured"
      }
    },

    "inputs": [],
    "equipment": [
      {
        "equipment_id": "SYN-METER-001",
        "type": "fictional measurement instrument"
      }
    ],

    "duration": {
      "value": null,
      "unit": "s",
      "status": "unknown"
    }
  },

  "method": {
    "method_name": "Synthetic measurement procedure",
    "protocol_id": "SYN-MEAS-PROT-001",
    "protocol_version": "1.0",
    "steps": [
      "Record fictional measurement",
      "Preserve instrument uncertainty"
    ]
  },

  "outcome": {
    "classification": "successful",
    "summary": "A fictional measured value was recorded.",
    "observations": [
      "Measurement completed."
    ],
    "failure_reasons": [],
    "suspected_causes": [],
    "limitations": [
      "Independent replication is not available."
    ]
  },

  "measurements": [
    {
      "measurement_id": "SYN-MEAS-005",
      "property": "example_property",
      "value": 9.8,
      "unit": "arbitrary_units",
      "uncertainty": {
        "value": 0.3,
        "unit": "arbitrary_units",
        "type": "instrument"
      },
      "replicate": 1
    }
  ],

  "uncertainty": {
    "noise_sources": [
      "Fictional instrument variation"
    ],
    "uncertainty_notes": [
      "Measurement uncertainty is illustrative."
    ]
  },

  "computational": {
    "performed": false
  },

  "experimental": {
    "performed": true,
    "laboratory_id": "SYN-LAB-001",
    "equipment_ids": [
      "SYN-METER-001"
    ],
    "repeat_count": 1,
    "verification_status": "synthetic_only"
  },

  "relationships": {
    "parent_record_ids": [
      "DAN-COMP-SYN-004"
    ],
    "prediction_record_ids": [
      "DAN-COMP-SYN-004"
    ],
    "experimental_record_ids": [],
    "related_failure_ids": [],
    "replication_record_ids": []
  },

  "permissions": {
    "local_access": "VERIFIED",
    "local_processing": "VERIFIED",
    "redistribution": "VERIFIED",
    "modification_translation": "VERIFIED",
    "commercial_use": "VERIFIED",
    "model_training": "VERIFIED",
    "rights_evidence_reference": "project_created_synthetic_fixture"
  },

  "quality": {
    "classification": "partial_context",
    "review_status": "synthetic_test",
    "missing_required_fields": [
      "independent replication"
    ],
    "validation_errors": []
  }
}
```

### Comparison record

The relationship should be represented independently so that neither original record is overwritten.

```json
{
  "schema_version": "0.1",
  "relationship_id": "DAN-REL-SYN-004",

  "relationship_type": "prediction_vs_experiment",

  "prediction_record_id": "DAN-COMP-SYN-004",
  "experimental_record_id": "DAN-EXP-SYN-005",

  "comparison": {
    "property": "example_property",
    "predicted_value": 10.5,
    "measured_value": 9.8,
    "unit": "arbitrary_units",
    "absolute_difference": 0.7,
    "comparison_status": "requires_review"
  },

  "analysis_reference": null,

  "limitations": [
    "Synthetic values only",
    "No independent replication",
    "Prediction uncertainty not characterized"
  ]
}
```

**What this example tests**

- Computational and experimental records are independent.
- Predictions are not presented as measurements.
- Both records can be linked.
- Comparisons preserve the original values.
- Differences can be evaluated without prematurely declaring a model correct or incorrect.

---

## 6. Proposed automated validation matrix

| Test | Expected behaviour |
|---|---|
| Valid successful record | Accept |
| Valid failed record | Accept |
| Valid inconclusive record | Accept |
| Missing record identifier | Reject |
| Unsupported schema version | Reject |
| Invalid evidence type | Reject |
| Invalid outcome classification | Reject |
| Unknown temperature | Preserve as unknown |
| Measured temperature of zero | Preserve as numeric zero |
| Missing measurement uncertainty | Report missing information |
| Prediction marked as experiment | Reject or flag inconsistency |
| Experimental record without measurement | Permit where scientifically appropriate, but report limitation |
| Missing provenance | Flag according to intended use |
| Unverified training permission | Do not authorize training |
| Duplicate record identifier | Reject or require explicit versioning |
| Malformed JSON | Reject safely |
| Oversized JSON | Reject safely |
| Invalid relationship reference | Reject or flag unresolved reference |
| Uppercase `VERIFIED` rights state | Accept when supported by rights evidence |
| Lowercase `verified` rights state | Reject as non-canonical |
| Unknown rights state | Reject |
| `UNVERIFIED` model-training permission | Do not authorize training |
| `RESTRICTED` redistribution permission | Enforce the restrictions |
| `PROHIBITED` model-training permission | Reject training |
| `synthetic_test` record status | Accept as a synthetic fixture |
| `synthetic_only` experimental status | Never treat as real experimental evidence |
| Unknown record status | Reject |
| Unknown verification status | Reject |
| Nested comparison structure | Accept |
| Legacy flat comparison structure | Reject or flag as incompatible with schema version 0.1 |

## 7. Recommended C++ test fixtures

Suggested future directory structure:

```text
tests/
└── fixtures/
    └── evidence/
        ├── successful_experiment.json
        ├── failed_experiment.json
        ├── inconclusive_experiment.json
        ├── computational_prediction.json
        ├── experimental_observation.json
        └── prediction_experiment_relationship.json
```

The examples should be converted into standalone fixture files and used by automated tests.

Do not place real restricted research records or private laboratory information in these public fixtures.

## 8. Expected implementation behaviour

The C++ Evidence Intelligence Layer should eventually be able to:

1. Load a JSON evidence record.
2. Validate its schema and field types.
3. Check evidence classifications.
4. Preserve source provenance.
5. Check rights metadata independently.
6. Identify missing context.
7. Preserve negative and inconclusive outcomes.
8. Validate measurements and units.
9. Maintain prediction–experiment relationships.
10. Return structured validation findings.

The system must not invent missing experimental conditions, infer unrecorded causes of failure or treat a computational result as experimental confirmation.

## 9. Acceptance criteria

This document is accepted as an initial test-fixture specification when:

- All four evidence scenarios are represented.
- The computational and experimental records are separate.
- A comparison relationship links the two records.
- Negative and inconclusive outcomes are preserved.
- Unknown values are not converted to zero.
- Synthetic data is clearly identified.
- Rights metadata is included.
- The examples can guide implementation of automated C++ validation tests.

---

All evidence examples in this document must conform to `DISCOVERY_READY_DATA_SPEC.md`. Rights states, evidence classifications, record statuses, verification statuses and relationship structures must use the canonical definitions in that specification. Changes to these definitions require a schema-version review and corresponding test updates.

## 10. Final documentation acceptance checklist

Before approving the three documents for implementation:

- [ ] Architecture Blueprint includes the formal mission and vision.
- [ ] Women's empowerment is expressed as a measurable project commitment.
- [ ] All three documents use uppercase canonical rights states.
- [ ] Every synthetic example is clearly identified as fictional.
- [ ] Record, review and experimental verification statuses are defined.
- [ ] Comparison records use one consistent nested structure.
- [ ] All 15 OWASP SAMM v2 practices are represented.
- [ ] JSON examples parse successfully.
- [ ] No proposed functionality is described as already implemented.
- [ ] Existing `DATA_GOVERNANCE.md` remains authoritative for data permissions.
- [ ] Existing C++ implementation and test compatibility are checked before coding.

**Release decision:** Documentation version 0.2 remains proposed until the changes are applied, reviewed and signed off.

**Engineering rule:** No source-code implementation should begin until the schema, status definitions, rights model and acceptance criteria have been agreed upon.

---

**End of document — DukeAI Nexus Evidence Schema Examples v0.1**
