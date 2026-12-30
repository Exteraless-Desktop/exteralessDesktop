// This is the source code of Exteraless Desktop.
//
// We do not and cannot prevent the use of our code,
// but be respectful and credit the original author.
#pragma once

#include <QtCore/QByteArray>
#include <QtCore/QString>

namespace ConfigBackup {

[[nodiscard]] bool SaveToFile(const QString &path, QString *error = nullptr);
[[nodiscard]] bool LoadFromFile(const QString &path, QString *error = nullptr);

} // namespace ConfigBackup
