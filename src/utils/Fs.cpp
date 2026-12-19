#include "utils/Fs.h"

#include <QFileInfo>

#if !defined(Q_OS_WIN)
#  include <sys/stat.h>
#endif

namespace mediaelch::utils {

#if !defined(Q_OS_WIN)
static bool statIsReg(const QByteArray& path)
{
    struct stat st {};
    return ::stat(path.constData(), &st) == 0 && S_ISREG(st.st_mode);
}
#endif

QString resolvedExistingPath(const QString& path)
{
#if defined(Q_OS_WIN)
    return QFileInfo::exists(path) ? path : QString{};
#else
    // NFS is byte-exact; on NFS shares the directory and filename may use different
    // normalization forms (NFC vs NFD). Try all four combinations so both
    // macOS-created dirs (NFD) and Linux-created files (NFC) can be found.
    QFileInfo info(path);
    const QString dirNfc  = info.absolutePath().normalized(QString::NormalizationForm_C);
    const QString dirNfd  = info.absolutePath().normalized(QString::NormalizationForm_D);
    const QString nameNfc = info.fileName().normalized(QString::NormalizationForm_C);
    const QString nameNfd = info.fileName().normalized(QString::NormalizationForm_D);

    if (statIsReg((dirNfc + '/' + nameNfc).toUtf8())) return dirNfc + '/' + nameNfc;

    const bool dirDiffers  = dirNfd  != dirNfc;
    const bool nameDiffers = nameNfd != nameNfc;
    if (!dirDiffers && !nameDiffers) return {};

    if (dirDiffers  && statIsReg((dirNfd + '/' + nameNfc).toUtf8())) return dirNfd + '/' + nameNfc;
    if (nameDiffers && statIsReg((dirNfc + '/' + nameNfd).toUtf8())) return dirNfc + '/' + nameNfd;
    if (dirDiffers  && nameDiffers && statIsReg((dirNfd + '/' + nameNfd).toUtf8())) return dirNfd + '/' + nameNfd;
    return {};
#endif
}

bool fileExists(const QString& path)
{
    return !resolvedExistingPath(path).isEmpty();
}

QString resolvedWritePath(const QString& path)
{
#if defined(Q_OS_WIN)
    return path;
#else
    // If the file already exists in any NFC/NFD form, overwrite it in-place to
    // avoid creating a duplicate alongside the existing file.
    const QString existing = resolvedExistingPath(path);
    if (!existing.isEmpty()) {
        return existing;
    }
    // New file: NFD directory (macOS-created NFS dirs are NFD) + NFC filename
    // (consistent with how Qt/QDirIterator normalises filenames on macOS).
    QFileInfo info(path);
    return info.absolutePath().normalized(QString::NormalizationForm_D) + '/'
           + info.fileName().normalized(QString::NormalizationForm_C);
#endif
}

} // namespace mediaelch::utils
