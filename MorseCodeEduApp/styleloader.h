/*
    Team Name: SwoleMates
    Date: 12/5/2025

    Assignment 9: Educational App: Morse Code
    GitHub Link: https://github.com/University-of-Utah-CS3505/a9-edu-app-f25-breckonoakley.git
    GitHub Names: Jaywix, BreckonOakley, u1470229, kennice-bby, jenna-dawson, u1514030

    Who checked file for code style: Breckon Oakley
*/
#ifndef STYLELOADER_H
#define STYLELOADER_H

#include <QString>

/// \brief Loads a QSS stylesheet from a resource or file path.
///        Returns the stylesheet contents, or an empty string if loading fails.
/// \param path Path to the QSS file (e.g., ":/styleFiles/styles.qss").
/// \return QString containing the loaded stylesheet.
QString loadStyle(const QString &path);

#endif // STYLELOADER_H
