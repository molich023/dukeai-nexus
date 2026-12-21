
#include "dukeai/document_ingestion.hpp"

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

    // Validate BOTH paths before either loader opens a file.
    const std::filesystem::path safe_text_path =
        approved_root_.resolve_regular_file(text_file);

    const std::filesystem::path safe_metadata_path =
        approved_root_.resolve_regular_file(metadata_file);

    // Load and validate metadata only after both paths are accepted.
    const DocumentMetadata metadata =
        metadata_loader_.load_json_file(
            safe_metadata_path.string());

    // Load the document using its validated canonical path.
    const LoadedDocument document =
        document_loader_.load_text_file(
            safe_text_path.string(),
            metadata.source_id,
            metadata.title,
            metadata.language);

    // Retriever performs final validation and transactional indexing.
    retriever.add_document(document, metadata);
}

} // namespace dukeai
