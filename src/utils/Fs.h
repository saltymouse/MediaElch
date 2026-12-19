#pragma once

#include <QString>

namespace mediaelch::utils {

/// Returns the actual filesystem path if \p path refers to a regular file, or
/// an empty string if no file is found.
///
/// Works around Apple bug FB8957502: on NFS/SMB volumes the directory and
/// filename may be stored in different Unicode normalization forms (NFC vs NFD),
/// and POSIX stat() is byte-exact. Tries all four (NFC|NFD dir) × (NFC|NFD name)
/// combinations and returns the first path that resolves to a real file.
/// Use the returned path for QFile::open() — it will work on macOS NFS.
QString resolvedExistingPath(const QString& path);

/// Returns true if \p path points to a regular file (in any NFC/NFD form).
bool fileExists(const QString& path);

/// Returns a path suitable for POSIX open() when writing \p path on NFS.
///
/// If the file already exists in any NFC/NFD form, returns that exact path so
/// the existing file is overwritten in-place (no duplicate created). For new
/// files, returns NFD directory + NFC filename.
QString resolvedWritePath(const QString& path);

} // namespace mediaelch::utils
