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
        const ApprovedRoot& approved_root);

    void ingest(
        const std::filesystem::path& text_file,
        const std::filesystem::path& metadata_file,
        Retriever& retriever) const;

private:
    const DocumentLoader& document_loader_;
    const DocumentMetadataLoader& metadata_loader_;
    const ApprovedRoot& approved_root_;
};

} // namespace dukeai
