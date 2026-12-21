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
