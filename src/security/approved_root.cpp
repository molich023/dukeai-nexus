#include "dukeai/approved_root.hpp"

#include <stdexcept>

namespace dukeai {

ApprovedRoot::ApprovedRoot(
    const std::filesystem::path& root_directory
) {
    if (root_directory.empty()) {
        throw std::invalid_argument(
            "Approved root directory cannot be empty."
        );
    }

    canonical_root_ = std::filesystem::canonical(root_directory);

    if (!std::filesystem::is_directory(canonical_root_)) {
        throw std::invalid_argument(
            "Approved root must be an existing directory."
        );
    }
}

std::filesystem::path ApprovedRoot::resolve_regular_file(
    const std::filesystem::path& requested_path
) const {
    if (requested_path.empty()) {
        throw std::invalid_argument(
            "Requested file path cannot be empty."
        );
    }

    const std::filesystem::path candidate =
        requested_path.is_absolute()
            ? requested_path
            : canonical_root_ / requested_path;

    const std::filesystem::path canonical_candidate =
        std::filesystem::canonical(candidate);

    if (!is_within_root(canonical_candidate)) {
        throw std::invalid_argument(
            "Requested file is outside the approved root."
        );
    }

    if (!std::filesystem::is_regular_file(canonical_candidate)) {
        throw std::invalid_argument(
            "Requested path does not identify a regular file."
        );
    }

    return canonical_candidate;
}

const std::filesystem::path&
ApprovedRoot::canonical_root() const noexcept {
    return canonical_root_;
}

bool ApprovedRoot::is_within_root(
    const std::filesystem::path& candidate
) const {
    auto root_it = canonical_root_.begin();
    auto candidate_it = candidate.begin();

    for (; root_it != canonical_root_.end();
         ++root_it, ++candidate_it) {
        if (candidate_it == candidate.end() ||
            *root_it != *candidate_it) {
            return false;
        }
    }

    return true;
}

} // namespace dukeai
