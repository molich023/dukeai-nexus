
#include "dukeai/approved_root.hpp"

#include <filesystem>
#include <fstream>
#include <iostream>
#include <stdexcept>
#include <string>
#include <system_error>

namespace {

int tests_passed = 0;
int tests_skipped = 0;

void check(bool condition, const std::string& message) {
    if (!condition) {
        throw std::runtime_error("FAIL: " + message);
    }

    ++tests_passed;
    std::cout << "PASS: " << message << '\n';
}

void skip(const std::string& message) {
    ++tests_skipped;
    std::cout << "SKIP: " << message << '\n';
}

void write_file(
    const std::filesystem::path& path,
    const std::string& content
) {
    std::ofstream output(path, std::ios::binary);

    if (!output) {
        throw std::runtime_error("Could not create test file.");
    }

    output.write(
        content.data(),
        static_cast<std::streamsize>(content.size())
    );

    if (!output) {
        throw std::runtime_error("Could not write test file.");
    }
}

template <typename Exception, typename Function>
void expect_exception(
    Function function,
    const std::string& description
) {
    try {
        function();
    } catch (const Exception&) {
        check(true, description);
        return;
    }

    throw std::runtime_error(
        "FAIL: expected exception: " + description
    );
}

} // namespace

int main() {
    namespace fs = std::filesystem;

    const fs::path test_directory =
        fs::temp_directory_path() / "dukeai_approved_root_tests";

    try {
        fs::remove_all(test_directory);

        const fs::path root = test_directory / "approved";
        const fs::path sibling = test_directory / "approved_evil";
        const fs::path outside = test_directory / "outside";

        fs::create_directories(root / "nested");
        fs::create_directories(sibling);
        fs::create_directories(outside);

        const fs::path valid_file = root / "sample.txt";
        const fs::path nested_file = root / "nested" / "nested.txt";
        const fs::path sibling_file = sibling / "sibling.txt";
        const fs::path outside_file = outside / "external.txt";

        write_file(valid_file, "Approved content.\n");
        write_file(nested_file, "Nested approved content.\n");
        write_file(sibling_file, "Sibling content.\n");
        write_file(outside_file, "External content.\n");

        // 1. Valid root construction.
        dukeai::ApprovedRoot approved_root(root);

        check(
            approved_root.canonical_root() == fs::canonical(root),
            "stores canonical approved root"
        );

        // 2. Relative file inside approved root.
        const fs::path relative_result =
            approved_root.resolve_regular_file("sample.txt");

        check(
            relative_result == fs::canonical(valid_file),
            "accepts relative file inside approved root"
        );

        // 3. Nested relative file inside approved root.
        const fs::path nested_result =
            approved_root.resolve_regular_file(
                fs::path("nested") / "nested.txt"
            );

        check(
            nested_result == fs::canonical(nested_file),
            "accepts nested relative file inside approved root"
        );

        // 4. Absolute path inside approved root.
        const fs::path absolute_result =
            approved_root.resolve_regular_file(valid_file);

        check(
            absolute_result == fs::canonical(valid_file),
            "accepts absolute path inside approved root"
        );

        // 5. Reject empty root.
        expect_exception<std::invalid_argument>(
            [] {
                dukeai::ApprovedRoot invalid_root("");
            },
            "rejects empty approved root"
        );

        // 6. Reject missing root.
        expect_exception<fs::filesystem_error>(
            [&] {
                dukeai::ApprovedRoot invalid_root(
                    test_directory / "missing_root"
                );
            },
            "rejects nonexistent approved root"
        );

        // 7. Reject a regular file as root.
        expect_exception<std::invalid_argument>(
            [&] {
                dukeai::ApprovedRoot invalid_root(valid_file);
            },
            "rejects regular file as approved root"
        );

        // 8. Reject empty requested path.
        expect_exception<std::invalid_argument>(
            [&] {
                approved_root.resolve_regular_file("");
            },
            "rejects empty requested path"
        );

        // 9. Reject missing file.
        expect_exception<fs::filesystem_error>(
            [&] {
                approved_root.resolve_regular_file("missing.txt");
            },
            "rejects missing file"
        );

        // 10. Reject a directory.
        expect_exception<std::invalid_argument>(
            [&] {
                approved_root.resolve_regular_file("nested");
            },
            "rejects directory instead of regular file"
        );

        // 11. Reject parent-directory traversal.
        expect_exception<std::invalid_argument>(
            [&] {
                approved_root.resolve_regular_file(
                    fs::path("..") / "outside" / "external.txt"
                );
            },
            "rejects parent-directory traversal"
        );

        // 12. Reject an absolute external path.
        expect_exception<std::invalid_argument>(
            [&] {
                approved_root.resolve_regular_file(outside_file);
            },
            "rejects absolute path outside approved root"
        );

        // 13. Reject sibling directory with similar name.
        expect_exception<std::invalid_argument>(
            [&] {
                approved_root.resolve_regular_file(sibling_file);
            },
            "rejects similar-prefix sibling directory"
        );

        // 14. Reject a nested traversal that escapes the root.
        expect_exception<std::invalid_argument>(
            [&] {
                approved_root.resolve_regular_file(
                    fs::path("nested") / ".." / ".." /
                    "outside" / "external.txt"
                );
            },
            "rejects nested traversal outside approved root"
        );

        // 15. Test a symlink pointing to an in-root file.
        std::error_code symlink_error;

        const fs::path internal_link = root / "internal_link.txt";

        fs::create_symlink(
            valid_file,
            internal_link,
            symlink_error
        );

        if (symlink_error) {
            skip(
                "in-root symlink test unsupported: " +
                symlink_error.message()
            );
        } else {
            const fs::path internal_result =
                approved_root.resolve_regular_file("internal_link.txt");

            check(
                internal_result == fs::canonical(valid_file),
                "accepts symlink resolving inside approved root"
            );
        }

        // 16. Test a symlink pointing outside the approved root.
        symlink_error.clear();

        const fs::path external_link = root / "external_link.txt";

        fs::create_symlink(
            outside_file,
            external_link,
            symlink_error
        );

        if (symlink_error) {
            skip(
                "external symlink test unsupported: " +
                symlink_error.message()
            );
        } else {
            expect_exception<std::invalid_argument>(
                [&] {
                    approved_root.resolve_regular_file(
                        "external_link.txt"
                    );
                },
                "rejects symlink resolving outside approved root"
            );
        }

        // 17. Verify the approved root itself remains unchanged.
        check(
            approved_root.canonical_root() == fs::canonical(root),
            "approved root remains unchanged after rejected requests"
        );

        fs::remove_all(test_directory);

        std::cout << "\nApprovedRoot checks passed: "
                  << tests_passed << '\n';

        std::cout << "ApprovedRoot checks skipped: "
                  << tests_skipped << '\n';

        return 0;
    } catch (const std::exception& error) {
        std::cerr << error.what() << '\n';
        std::cerr << "Test files retained at: "
                  << test_directory << '\n';
        return 1;
    }
}
