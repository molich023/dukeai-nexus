
#pragma once

#include "dukeai/approved_root.hpp"
#include "dukeai/document_loader.hpp"
#include "dukeai/document_metadata_loader.hpp"
#include "dukeai/retriever.hpp"

#include <string>

namespace dukeai {

class DocumentIngestion {
public:
    // All three dependencies must outlive this coordinator.
    DocumentIngestion(
        const DocumentLoader& document_loader,
        const DocumentMetadataLoader& metadata_loader,
        const ApprovedRoot& approved_root);

    // Loads, validates and indexes one document.
    // Both file paths must resolve inside the approved root.
    //
    // Relative paths are interpreted relative to the approved root.
    // Absolute paths are accepted only if they remain inside it.
    void ingest(
        const std::string& text_file,
        const std::string& metadata_file,
        Retriever& retriever) const;

private:
    const DocumentLoader& document_loader_;
    const DocumentMetadataLoader& metadata_loader_;
    const ApprovedRoot& approved_root_;
};

} // namespace dukeai
