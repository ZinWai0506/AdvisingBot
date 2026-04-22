#pragma once

#include <QMap>
#include <QString>
#include <QStringList>
#include <QVector>

struct SemesterPlan {
    int number = 0;
    int credits = 0;
    QStringList courses;
};

struct ProgramPlan {
    QString majorCode;
    QString majorName;
    int years = 0;
    int totalCredits = 0;
    QVector<SemesterPlan> recommendedSemesters;
    QVector<SemesterPlan> degreeWorksSemesters;

    int completedCreditsBeforeSemester(int semesterNumber) const;
};

struct ClubInfo {
    QString name;
    QString description;
    QString social;
    QString email;
    QString signupLink;
};

struct InfoCard {
    QString title;
    QString body;
    QString linkLabel;
    QString linkUrl;
};

struct CampusLocationInfo {
    QString name;
    QString address;
    QString detail;
};

class AdvisorDataStore {
public:
    AdvisorDataStore();

    bool isValid() const;
    QString dataRoot() const;
    QStringList errorMessages() const;

    QStringList availableMajors() const;
    QString majorName(const QString &majorCode) const;
    QVector<int> availablePlans(const QString &majorCode) const;
    ProgramPlan program(const QString &majorCode, int years) const;

    QVector<ClubInfo> clubs() const;
    QVector<InfoCard> financialAidCards() const;
    QVector<CampusLocationInfo> campusLocations() const;
    QStringList transferDestinations() const;
    QStringList transferChecklist() const;
    QString transferContact() const;

private:
    QString m_dataRoot;
    QStringList m_errors;
    QMap<QString, QString> m_majorNames;
    QMap<QString, QMap<int, ProgramPlan>> m_programs;
    QVector<ClubInfo> m_clubs;
    QVector<InfoCard> m_financialAidCards;
    QVector<CampusLocationInfo> m_locations;
    QStringList m_transferDestinations;
    QStringList m_transferChecklist;
    QString m_transferContact;

    QString resolveDataRoot() const;
    QStringList readLines(const QString &relativePath) const;
    void loadPrograms();
    void loadClubs();
    void loadStaticSections();

    ProgramPlan loadProgram(const QString &majorCode,
                            const QString &majorName,
                            int years,
                            const QString &degreeWorksFile,
                            const QStringList &semesterFiles) const;
    QVector<SemesterPlan> loadRecommendedSemesters(const QStringList &semesterFiles) const;
    QVector<SemesterPlan> loadDegreeWorks(const QString &relativePath, int *totalCreditsOut) const;

    static QStringList parseCsvRow(const QString &line);
};
