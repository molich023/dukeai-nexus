
#include "dukeai/document_ingestion.hpp"

#include <filesystem>

namespace dukeai {

DocumentIngestion::DocumentIngestion(
    const DocumentLoader& document_loader,
    const DocumentMetadataLoader& metadata_loader,
    const ApprovedRoot& approved_root)
    : document_loader_(document_loader),
      metadata_loader_(metadata_loader),
      approved_root_(approved_root) {}

void DocumentIngestion::ingest(
    const std::string& text_file,
    const std::string& metadata_file,
    Retriever& retriever) const {

    // Validate both paths before opening either file.
    const std::filesystem::path safe_text_path =
        approved_root_.resolve_regular_file(text_file);

    const std::filesystem::path safe_metadata_path =
        approved_root_.resolve_regular_file(metadata_file);

    // Load metadata after both paths have passed validation.
    const DocumentMetadata metadata =
        metadata_loader_.load_json_file(
            safe_metadata_path.string());

    // Load document through its validated canonical path.
    const LoadedDocument document =
        document_loader_.load_text_file(
            safe_text_path.string(),
            metadata.source_id,
            metadata.title,
            metadata.language);

    // Validate metadata against the document and index it.
    retriever.add_document(document, metadata);
}

} // namespace dukeai
