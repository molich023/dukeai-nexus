# DukeAI Nexus — Architecture & Research Blueprint
**Version:** 0.1 (proposed)  
**Date:** 19 December 2026  
**Status:** Design blueprint; not yet implemented  
**Repository:** `molich023/dukeai-nexus` (`main`)

## 1. Executive direction

DukeAI Nexus remains an offline-first, African-context AI research project. This blueprint extends the existing C++17 prototype; it does not replace the current project or claim that planned capabilities already exist.

The long-term research objective is a compact, resource-aware scientific intelligence system that distinguishes:
- established observations;
- computational predictions;
- experimentally observed outcomes;
- failed and inconclusive outcomes;
- conditional physical constraints;
- unresolved uncertainty.

No model can be guaranteed to possess complete physical truth. The engineering objective is to make claims traceable, assumptions explicit, constraints testable, uncertainty measurable, and experimental validation independent.

1.1 Vision, mission and inclusive participation

Vision

An inclusive African scientific and technological ecosystem in which people, regardless of gender, background or location, can access, contribute to and benefit from responsible artificial intelligence, scientific discovery and digital innovation.

Mission

To develop accessible, offline-first African AI research technologies that strengthen local scientific capacity, preserve and advance African knowledge, support responsible innovation, and expand opportunities for women and girls in artificial intelligence, computing, cybersecurity, scientific research and engineering.

Our commitments

DukeAI Nexus will work towards:

Making AI and scientific computing education more accessible to African communities, including underserved and rural communities.

Encouraging women's and girls' participation in AI, software engineering, cybersecurity, scientific research and technology leadership.

Supporting mentorship, practical training, research participation and opportunities for women developers, researchers and educators.

Promoting the preservation and responsible use of African languages, cultural heritage and community knowledge.

Encouraging collaboration with universities, research institutions, women-in-STEM organizations and African technology communities.

Measuring participation and impact through appropriate indicators, such as training participation, mentorship opportunities, research contributions and leadership representation.

These commitments are project objectives. They must not be presented as completed programmes or achieved impact until evidence supports those claims.

## 2. Verified repository baseline

A read-only inspection of the repository's `main` branch on 19 December 2026 confirmed the README describes:
- C++17 research prototype;
- linear energy ranker with pairwise margin-training support, tested on a synthetic fixture;
- basic text tokenization and feature extraction;
- local plain-text document loading;
- structured JSON metadata and validation;
- deterministic paragraph-level lexical retrieval;
- source and file provenance;
- unified ingestion;
- English and Kiswahili retrieval demonstration;
- CMake/CTest tests.

The README explicitly says natural-language generation, translation, semantic retrieval and JEPA are not implemented. The CMake file builds the existing C++ library and test executables.

The existing `docs/DATA_GOVERNANCE.md` establishes important controls:
- public availability is not permission to redistribute or train;
- access, local processing, redistribution, translation, commercial use and model-training permissions are separate decisions;
- `UNVERIFIED` rights must remain unapproved for public redistribution and public model training;
- private books, extracted research documents, credentials, personal data and unverified external resources must not enter the public repository.

This blueprint preserves those controls.

## 3. Target architecture

### 3.1 C++17 offline core — retained

Keep the existing C++ core responsible for:
- document ingestion and bounded loading;
- metadata parsing and validation;
- tokenization and feature extraction;
- lexical retrieval and ranking;
- provenance and evidence-record validation;
- deterministic constraint checks;
- offline runtime, resource limits and local storage interfaces.

Do not rewrite the existing core merely to adopt another language.

### 3.2 Python integration layer — optional

Use Python for:
- neural-model research, training and fine-tuning experiments;
- scientific dataset preparation and analysis;
- DFT workflow orchestration and result parsing;
- model evaluation and reproducible experiments;
- optional adapters to established scientific software.

Python components must be optional and must not become a hidden runtime dependency of the minimal C++ offline build.

### 3.3 Rust integration layer — optional

Evaluate Rust for:
- memory-safe data transformation and validation services;
- secure adapters and process boundaries;
- model-serving or inference adapters where justified;
- bounded, well-defined interfaces to external tools.

Rust is an integration option, not a requirement to rewrite working C++ modules.

### 3.4 Three new intelligence layers

**A. Evidence Intelligence Layer**
- discovery-ready records;
- provenance and rights metadata;
- decision context;
- experimental conditions;
- positive, negative and inconclusive outcomes;
- measurement noise and uncertainty;
- computational-to-experimental linkage;
- corrections, versioning and audit trail.

**B. Reasoning and Intelligence Layer**
- evidence-grounded retrieval and comparison;
- contradiction detection;
- uncertainty-aware responses and abstention;
- energy-based model research;
- physical constraint evaluation;
- optional pretrained neural model integration;
- domain and language context.

**C. Evaluation and Learning Layer**
- held-out benchmark sets;
- factual and source-grounding evaluation;
- physical-consistency tests;
- uncertainty calibration;
- failure analysis;
- human-reviewed corrections;
- outcome feedback;
- regression tests and model/data version tracking.

These are proposed components, not implemented features.

## 4. Discovery-Ready Data Standard

Every dataset is assessed against five mandatory dimensions.

### 4.1 Decision context — full context
Record the question, objective, intended decision, alternatives, hypotheses, assumptions, constraints, domain, environment, decision history, and intended use.

### 4.2 Conditions and provenance
Where applicable, record:
- source identity, author, publisher, DOI or stable identifier;
- publication and acquisition dates;
- method and protocol;
- sample composition and preparation;
- equipment and instrument identifiers;
- calibration status;
- temperature, pressure, concentration, ratios, duration and atmosphere;
- location and environmental conditions;
- operator or responsible institution where lawful and appropriate;
- software, model and version;
- boundary and initial conditions.

Unknown values must be explicitly unknown. Never invent missing context.

### 4.3 Negative outcomes
Preserve failed experiments, failed predictions, null results, inconclusive outcomes, rejected hypotheses, adverse observations and unsuccessful parameter settings. Record the reason only when known, and distinguish confirmed causes from suspected explanations.

A failure under one set of conditions is not proof of universal impossibility.

### 4.4 Uncertainty and noise
Preserve raw observations where permitted, instrument resolution, measurement error, repeatability, variance, confidence intervals, missingness, outliers, sensor drift, environmental interference and computational approximations. Do not silently clean away inconvenient observations. Any filtering or transformation must be reproducible and retain a link to the original data.

### 4.5 Computational–experimental linkage
Link the original prediction to:
- model and software version;
- calculation method and parameters;
- input structure or configuration;
- predicted values and uncertainty;
- experimental protocol and conditions;
- raw and processed measurements;
- measured values and uncertainty;
- discrepancy analysis;
- independent review and verification status.

Never relabel a computational prediction as an experimental result.

## 5. Dataset admission and permissions

Scientific quality and legal permission are separate gates.

Suggested data quality states:
- `DISCOVERY_READY`: context sufficiently documented for a specified use and reviewed.
- `PARTIAL_CONTEXT`: useful for limited retrieval or research; missing context explicitly recorded.
- `CONTEXT_INSUFFICIENT`: quarantined from strong scientific claims and high-confidence training.
- `UNDER_REVIEW`: awaiting scientific or rights review.

Rights states must continue to follow `docs/DATA_GOVERNANCE.md`: `VERIFIED`, `UNVERIFIED`, `RESTRICTED`, `PROHIBITED`.

Maintain separate permissions for local access, local processing, redistribution, modification/translation, commercial use and model training. A quality label never overrides a rights restriction.

## 6. Energy-based AI and physical constraints

The existing `EnergyRanker` is a linear ranking component with pairwise margin-training support. It is not yet a general scientific energy-based model.

Research progression:
1. Define state, context, candidate and energy representations for one bounded scientific task.
2. Establish simple baselines and synthetic tests.
3. Train an energy model on appropriately licensed, curated examples.
4. test calibration, out-of-distribution behaviour and failure modes;
5. compare against independent simulation and experimental observations;
6. add verified outcome feedback under controlled versioning.

An energy score is not a truth score. Low energy does not prove synthesis, stability, feasibility or experimental success.

### PhysicalConstraintEngine (proposed)
Represent and test:
- mass, energy and charge conservation;
- dimensional consistency and units;
- thermodynamic constraints;
- boundary and initial conditions;
- symmetry and invariance;
- stoichiometry and composition;
- domain-specific stability and feasibility constraints.

Classify constraints:
- `HARD`: mathematically or physically required under stated assumptions;
- `CONDITIONAL`: valid only within specified assumptions or regimes;
- `EMPIRICAL`: supported by observations but subject to revision.

A violation should return the constraint, assumptions, units, inputs and diagnostic. Unknown or out-of-domain cases should produce `UNRESOLVED`, not an invented impossibility label.

The model should learn the boundary of validated knowledge, not treat unfamiliar outcomes as impossible.

## 7. DFT and scientific simulation integration

Do not claim DukeAI Nexus independently implements rigorous DFT. Integrate and validate established scientific engines through optional adapters.

Candidates for evaluation:
- Quantum ESPRESSO: plane-wave DFT, electronic structure, forces, stresses and structural optimization.
- CP2K: quantum chemistry and solid-state simulations, DFT and molecular dynamics.
- PySCF: Python-oriented quantum chemistry and DFT.

Before adoption, review each project's licence, supported platform, dependencies, data formats and redistribution obligations. Prefer invoking external executables or documented APIs through isolated adapters; do not copy code into the C++ core without a licence review.

Every DFT run must preserve, as applicable:
- engine and version;
- exchange-correlation functional;
- basis set and pseudopotential identity/version;
- charge and spin;
- geometry, composition and boundary conditions;
- k-point mesh;
- plane-wave and density cutoffs;
- SCF and geometry convergence settings;
- temperature and other physical conditions;
- input files, logs, output files and checksums;
- convergence and stability diagnostics;
- uncertainty and known methodological limitations.

Convergence studies and benchmark systems are required. Cross-code agreement is useful but does not eliminate shared theoretical errors. DFT remains an approximation, not experimental ground truth.

## 8. Experimental validation

Separate three evidence stages:
1. **Computational validation:** numerical convergence, reproducibility and independent calculations.
2. **Experimental validation:** actual measurements with documented protocol, equipment, calibration, conditions and raw observations.
3. **Reproducibility validation:** repeat tests and, where possible, independent laboratory replication.

A laboratory integration interface may ingest instrument files, protocols, calibration records and observations. It must not claim that DukeAI conducted a physical experiment unless a real, documented instrument workflow did so.

Physical experimentation requires qualified partners, facilities, safety reviews, approvals and budgets. Autonomous lab operation is a later research stage, not a current capability.

## 9. OWASP SAMM integration

Adopt OWASP SAMM v2 as a continuous software-assurance framework. SAMM is organized around five business functions and fifteen security practices:

- **Governance:** Strategy & Metrics; Policy & Compliance; Education & Guidance.
- **Design:** Threat Assessment; Security Requirements; Secure Architecture.
- **Implementation:** Secure Build; Secure Deployment; Defect Management.
- **Verification:** Architecture Assessment; Requirements-driven Testing; Security Testing.
- **Operations:** Incident Management; Environment Management; Operational Management.

Initial project application:
- maintain a lightweight SAMM self-assessment and improvement backlog;
- threat-model document ingestion, parsers, model adapters, local files and any network boundary;
- define security requirements for untrusted data, path confinement, resource limits, secrets, dependency integrity and model artefacts;
- keep reproducible builds and automated tests;
- scan dependencies and review licences;
- test malformed files, oversized inputs, path traversal, parser failures and model-adapter isolation;
- document vulnerability intake, incident response and release procedures.

Do not claim SAMM certification. SAMM is a maturity model and improvement framework, not a product certification.

## 10. Evaluation framework

Create the DukeAI Nexus Evidence & Reasoning Benchmark (DNERB), with versioned, held-out test sets.

Measure:
- factual correctness;
- evidence citation and traceability;
- retrieval relevance;
- contradiction detection;
- physical-constraint violation detection;
- uncertainty calibration and appropriate abstention;
- prediction-to-experiment error where paired data exist;
- robustness to noise and missing context;
- English and Kiswahili performance;
- offline latency, memory and energy consumption.

Report baselines before setting targets. Keep test data separate from training and tuning. Do not use benchmark scores as proof of physical discovery.

## 11. Implementation sequence

### Milestone 0 — Read-only audit
Inspect the current repository, file tree, build, tests, security controls, metadata schema and EnergyRanker. Produce a gap analysis. No source changes.

### Milestone 1 — Architecture and schemas
Approve interface contracts and versioned evidence schema. Add synthetic, project-created fixtures only after review.

### Milestone 2 — Evidence Intelligence Layer
Implement evidence records, provenance, condition fields, outcomes, uncertainty and validation in C++ with tests.

### Milestone 3 — Reasoning and constraints
Add evidence comparison, contradiction handling, abstention and an initial deterministic constraint engine. Do not yet claim general scientific reasoning.

### Milestone 4 — DNERB and feedback
Build held-out tests, baseline metrics, controlled corrections and regression evaluation.

### Milestone 5 — Optional Python/Rust adapters
Add only when a specific capability requires them. Preserve the minimal C++ offline build.

### Milestone 6 — Scientific computing pilots
Select one narrowly scoped domain and one reproducible DFT benchmark. Validate calculations before expanding to materials discovery.

### Milestone 7 — Experimental partnership
Develop a laboratory protocol and evidence-ingestion pilot with qualified researchers and facilities.

### Milestone 8 — Model research
Evaluate suitable pretrained small models and energy-based approaches against the same benchmarks. Train or fine-tune only with permitted data and measurable evidence of improvement.

## 12. Non-negotiable engineering controls

- C++ remains the offline core.
- Python and Rust integrations are optional and isolated.
- No capability is labelled implemented until code and tests demonstrate it.
- Predictions, simulations and experiments remain distinct evidence types.
- Unknown values remain unknown.
- Failed and inconclusive results are preserved.
- Noise is documented, not silently removed.
- Rights approval is separate from scientific quality.
- Public repository contains only approved material.
- No credentials, private datasets or restricted research records in Git.
- No autonomous external action or physical experiment without explicit authorization and safety controls.
- No GitHub edit, commit, push, branch creation or deployment without the owner's explicit approval.

## 13. Initial acceptance criteria

The first implementation milestone is accepted only when:
1. Existing build and tests remain passing.
2. Existing retrieval demonstration remains functional.
3. A versioned evidence record can be parsed and validated.
4. Missing conditions are explicitly represented.
5. Positive, negative and inconclusive outcomes can be stored.
6. Provenance and rights states are preserved independently.
7. Invalid, oversized and inconsistent records are rejected safely.
8. Tests demonstrate that predictions are not labelled as experiments.
9. Documentation labels proposed versus implemented capabilities accurately.

---
**Project principle:** DukeAI Nexus must not merely learn the cookbook. It must preserve the ingredients, conditions, instruments, procedures, uncertainties, failures and measured outcomes — and know the limits of what its evidence can establish.
