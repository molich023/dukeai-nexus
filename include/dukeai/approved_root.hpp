
#pragma once

#include <filesystem>

namespace dukeai {

/**
 * @brief Restricts file access to regular files inside an approved directory.
 *
 * Requested paths are canonicalized before acceptance. Paths resolving
 * outside the approved root are rejected.
 *
 * This path validation does not eliminate TOCTOU races between validation
 * and the eventual opening of a file.
 */
class ApprovedRoot {
public:
    /**
     * @brief Construct an approved root directory.
     */
    explicit ApprovedRoot(
        const std::filesystem::path& root_directory
    );

    /**
     * @brief Resolve and validate a regular file inside the approved root.
     *
     * Relative paths are interpreted relative to the approved root.
     * Absolute paths are accepted only when their canonical target
     * remains inside the approved root.
     */
    std::filesystem::path resolve_regular_file(
        const std::filesystem::path& requested_path
    ) const;

    /**
     * @brief Return the canonical approved root.
     */
    const std::filesystem::path& canonical_root() const noexcept;

private:
    std::filesystem::path canonical_root_;

    bool is_within_root(
        const std::filesystem::path& candidate
    ) const;
};

} // namespace dukeai
