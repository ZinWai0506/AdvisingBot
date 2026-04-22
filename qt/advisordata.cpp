#include "advisordata.h"

#include <algorithm>

#include <QCoreApplication>
#include <QDir>
#include <QFile>
#include <QFileInfo>
#include <QRegularExpression>
#include <QTextStream>

namespace {

QString cleanedLine(const QString &line)
{
    return line.trimmed();
}

} // namespace

int ProgramPlan::completedCreditsBeforeSemester(int semesterNumber) const
{
    int total = 0;
    for (const SemesterPlan &semester : recommendedSemesters) {
        if (semester.number < semesterNumber) {
            total += semester.credits;
        }
    }
    return total;
}

AdvisorDataStore::AdvisorDataStore()
{
    m_majorNames.insert("CNT", "Computer Network Technology");
    m_majorNames.insert("GIS", "Geographic Information Science");
    m_majorNames.insert("CIS", "Computer Information Systems");
    m_majorNames.insert("CS", "Computer Science");

    m_dataRoot = resolveDataRoot();
    if (m_dataRoot.isEmpty()) {
        m_errors << "Could not find the advisement and features folders.";
        return;
    }

    loadPrograms();
    loadClubs();
    loadStaticSections();
}

bool AdvisorDataStore::isValid() const
{
    return !m_dataRoot.isEmpty();
}

QString AdvisorDataStore::dataRoot() const
{
    return m_dataRoot;
}

QStringList AdvisorDataStore::errorMessages() const
{
    return m_errors;
}

QStringList AdvisorDataStore::availableMajors() const
{
    QStringList majors = {"CNT", "GIS", "CIS", "CS"};
    QStringList filtered;
    for (const QString &major : majors) {
        if (m_programs.contains(major)) {
            filtered << major;
        }
    }
    return filtered;
}

QString AdvisorDataStore::majorName(const QString &majorCode) const
{
    return m_majorNames.value(majorCode, majorCode);
}

QVector<int> AdvisorDataStore::availablePlans(const QString &majorCode) const
{
    QVector<int> plans;
    const auto majorIt = m_programs.constFind(majorCode);
    if (majorIt == m_programs.constEnd()) {
        return plans;
    }

    const QList<int> keys = majorIt->keys();
    for (int years : keys) {
        plans.append(years);
    }
    std::sort(plans.begin(), plans.end());
    return plans;
}

ProgramPlan AdvisorDataStore::program(const QString &majorCode, int years) const
{
    return m_programs.value(majorCode).value(years);
}

QVector<ClubInfo> AdvisorDataStore::clubs() const
{
    return m_clubs;
}

QVector<InfoCard> AdvisorDataStore::financialAidCards() const
{
    return m_financialAidCards;
}

QVector<CampusLocationInfo> AdvisorDataStore::campusLocations() const
{
    return m_locations;
}

QStringList AdvisorDataStore::transferDestinations() const
{
    return m_transferDestinations;
}

QStringList AdvisorDataStore::transferChecklist() const
{
    return m_transferChecklist;
}

QString AdvisorDataStore::transferContact() const
{
    return m_transferContact;
}

QString AdvisorDataStore::resolveDataRoot() const
{
    QStringList candidates;

    auto appendCandidate = [&candidates](const QString &candidate) {
        const QString clean = QDir(candidate).absolutePath();
        if (!clean.isEmpty() && !candidates.contains(clean)) {
            candidates << clean;
        }
    };

    appendCandidate(QDir::currentPath());
    appendCandidate(QCoreApplication::applicationDirPath());

    QDir current(QDir::currentPath());
    for (int i = 0; i < 6; ++i) {
        appendCandidate(current.absolutePath());
        if (!current.cdUp()) {
            break;
        }
    }

    QDir appDir(QCoreApplication::applicationDirPath());
    for (int i = 0; i < 6; ++i) {
        appendCandidate(appDir.absolutePath());
        if (!appDir.cdUp()) {
            break;
        }
    }

    for (const QString &candidate : candidates) {
        const bool hasAdvisement = QFileInfo::exists(QDir(candidate).filePath("advisement/CNT/degreeworks_cnt_2years.txt"));
        const bool hasFeatures = QFileInfo::exists(QDir(candidate).filePath("features/Spring 2021 Club & SGA Information - Sheet1.csv"));
        if (hasAdvisement && hasFeatures) {
            return candidate;
        }
    }

    return {};
}

QStringList AdvisorDataStore::readLines(const QString &relativePath) const
{
    QStringList lines;
    QFile file(QDir(m_dataRoot).filePath(relativePath));
    if (!file.open(QIODevice::ReadOnly | QIODevice::Text)) {
        return lines;
    }

    QTextStream stream(&file);
    while (!stream.atEnd()) {
        lines << stream.readLine();
    }
    return lines;
}

void AdvisorDataStore::loadPrograms()
{
    struct ProgramSource {
        QString majorCode;
        QString majorName;
        int years = 0;
        QString degreeWorksFile;
        QStringList semesterFiles;
    };

    const QVector<ProgramSource> sources = {
        {"CNT", m_majorNames.value("CNT"), 2, "advisement/CNT/degreeworks_cnt_2years.txt",
         {"advisement/CNT/2year_sem1.txt", "advisement/CNT/2year_sem2.txt", "advisement/CNT/2year_sem3.txt", "advisement/CNT/2year_sem4.txt"}},
        {"CNT", m_majorNames.value("CNT"), 3, "advisement/CNT/degreeworks_cnt_3years.txt",
         {"advisement/CNT/3year_sem1.txt", "advisement/CNT/3year_sem2.txt", "advisement/CNT/3year_sem3.txt", "advisement/CNT/3year_sem4.txt", "advisement/CNT/3year_sem5.txt"}},
        {"GIS", m_majorNames.value("GIS"), 2, "advisement/GIS/degreeworks_gis_2years.txt",
         {"advisement/GIS/2year_sem1GIS.txt", "advisement/GIS/2year_sem2GIS.txt", "advisement/GIS/2year_sem3GIS.txt", "advisement/GIS/2year_sem4GIS.txt"}},
        {"GIS", m_majorNames.value("GIS"), 3, "advisement/GIS/degreeworks_gis_3years.txt",
         {"advisement/GIS/3year_sem1GIS.txt", "advisement/GIS/3year_sem2GIS.txt", "advisement/GIS/3year_sem3GIS.txt", "advisement/GIS/3year_sem4GIS.txt", "advisement/GIS/3year_sem5GIS.txt"}},
        {"CIS", m_majorNames.value("CIS"), 2, "advisement/CIS/degreeworks_cis_2years.txt",
         {"advisement/CIS/2year_sem1CIS.txt", "advisement/CIS/2year_sem2CIS.txt", "advisement/CIS/2year_sem3CIS.txt", "advisement/CIS/2year_sem4CIS.txt"}},
        {"CS", m_majorNames.value("CS"), 2, "advisement/CS/degreeworks_cs_2years.txt",
         {"advisement/CS/2year_sem1CS.txt", "advisement/CS/2year_sem2CS.txt", "advisement/CS/2year_sem3CS.txt", "advisement/CS/2year_sem4CS.txt"}},
        {"CS", m_majorNames.value("CS"), 3, "advisement/CS/degreeworks_cs_3years.txt",
         {"advisement/CS/3year_sem1CS.txt", "advisement/CS/3year_sem2CS.txt", "advisement/CS/3year_sem3CS.txt", "advisement/CS/3year_sem4CS.txt", "advisement/CS/3year_sem5CS.txt"}},
    };

    for (const ProgramSource &source : sources) {
        ProgramPlan plan = loadProgram(source.majorCode,
                                       source.majorName,
                                       source.years,
                                       source.degreeWorksFile,
                                       source.semesterFiles);
        m_programs[source.majorCode].insert(source.years, plan);
    }
}

void AdvisorDataStore::loadClubs()
{
    const QStringList lines = readLines("features/Spring 2021 Club & SGA Information - Sheet1.csv");
    for (const QString &line : lines) {
        if (line.trimmed().isEmpty()) {
            continue;
        }

        const QStringList fields = parseCsvRow(line);
        ClubInfo club;
        club.name = fields.value(0).trimmed();
        club.description = fields.value(1).trimmed();
        club.social = fields.value(2).trimmed();
        club.email = fields.value(3).trimmed();
        club.signupLink = fields.value(4).trimmed();

        if (!club.name.isEmpty()) {
            m_clubs.append(club);
        }
    }
}

void AdvisorDataStore::loadStaticSections()
{
    m_financialAidCards = {
        {"Grants",
         "Grant funding does not need to be repaid. The original project notes that students 24 and older may qualify for independent aid based on their own taxes.",
         "Learn about FAFSA",
         "https://studentaid.gov/h/apply-for-aid/fafsa"},
        {"Loans",
         "Loans must be repaid. Subsidized loans avoid interest while enrolled; unsubsidized loans begin accruing interest right away.",
         "Federal loan overview",
         "https://studentaid.gov/understand-aid/types/loans"},
        {"Scholarships",
         "Scholarships are gift aid. The project specifically mentions Moneyworks through the student portal plus essay-based and community scholarships.",
         "Search scholarships",
         "https://www.bmcc.cuny.edu/finaid/scholarships/"},
        {"Office Hours",
         "Panther Station hours in the repo are Monday to Friday, 9 a.m. to 5 p.m.",
         "BMCC Financial Aid",
         "https://www.bmcc.cuny.edu/finaid/"},
        {"Contact",
         "Reach the financial aid office at finaid@bmcc.cuny.edu or by phone at (212) 220-1430.",
         "Email Financial Aid",
         "mailto:finaid@bmcc.cuny.edu"},
    };

    m_locations = {
        {"Fiterman Hall", "245 Greenwich St.", "Often used for classroom instruction and student services in the downtown campus cluster."},
        {"Murray Building", "70 Murray Street", "A smaller BMCC site a short walk from the main campus."},
        {"Main Campus", "199 Chambers St.", "The central BMCC location and home base for the Transfer Center mentioned in the original project."},
    };

    m_transferDestinations = {
        "NYC College of Technology (City Tech) - Computer Systems Technology",
        "City College of New York (CCNY) - Computer Science",
        "Baruch College - Computer Information Systems",
        "John Jay College of Criminal Justice - Computer Science and Information Security",
    };

    m_transferChecklist = {
        "Maintain at least a 2.0 GPA. Some programs expect 2.5 or higher.",
        "Complete the associate degree before transferring when possible.",
        "Meet with a transfer advisor at the BMCC Transfer Center.",
        "Use CUNYfirst for CUNY transfer applications.",
    };

    m_transferContact = "BMCC Transfer Center: Room S-348, 199 Chambers St. | Phone: (212) 220-8195 | Website: www.bmcc.cuny.edu/transfer";
}

ProgramPlan AdvisorDataStore::loadProgram(const QString &majorCode,
                                          const QString &majorName,
                                          int years,
                                          const QString &degreeWorksFile,
                                          const QStringList &semesterFiles) const
{
    ProgramPlan plan;
    plan.majorCode = majorCode;
    plan.majorName = majorName;
    plan.years = years;
    plan.recommendedSemesters = loadRecommendedSemesters(semesterFiles);
    plan.degreeWorksSemesters = loadDegreeWorks(degreeWorksFile, &plan.totalCredits);

    if (plan.totalCredits == 0) {
        for (const SemesterPlan &semester : plan.degreeWorksSemesters) {
            plan.totalCredits += semester.credits;
        }
    }

    return plan;
}

QVector<SemesterPlan> AdvisorDataStore::loadRecommendedSemesters(const QStringList &semesterFiles) const
{
    QVector<SemesterPlan> semesters;

    for (int index = 0; index < semesterFiles.size(); ++index) {
        const QStringList lines = readLines(semesterFiles.at(index));
        if (lines.isEmpty()) {
            continue;
        }

        SemesterPlan semester;
        semester.number = index + 1;
        semester.credits = cleanedLine(lines.first()).toInt();

        for (int i = 1; i < lines.size(); ++i) {
            const QString line = cleanedLine(lines.at(i));
            if (!line.isEmpty()) {
                semester.courses << line;
            }
        }

        semesters.append(semester);
    }

    return semesters;
}

QVector<SemesterPlan> AdvisorDataStore::loadDegreeWorks(const QString &relativePath, int *totalCreditsOut) const
{
    QVector<SemesterPlan> semesters;
    if (totalCreditsOut != nullptr) {
        *totalCreditsOut = 0;
    }

    const QStringList lines = readLines(relativePath);
    if (lines.isEmpty()) {
        return semesters;
    }

    const QRegularExpression totalCreditsPattern("(\\d+)\\s*Credits?", QRegularExpression::CaseInsensitiveOption);
    const QRegularExpression semesterPattern("Semester\\s*\\[?(\\d+)\\]?\\s*\\((\\d+)\\s*Credits?\\)",
                                             QRegularExpression::CaseInsensitiveOption);

    const QRegularExpressionMatch totalMatch = totalCreditsPattern.match(lines.first());
    if (totalCreditsOut != nullptr && totalMatch.hasMatch()) {
        *totalCreditsOut = totalMatch.captured(1).toInt();
    }

    SemesterPlan currentSemester;
    bool inSemester = false;

    for (const QString &rawLine : lines) {
        const QString line = cleanedLine(rawLine);
        if (line.isEmpty() || line == "---") {
            continue;
        }

        const QRegularExpressionMatch semesterMatch = semesterPattern.match(line);
        if (semesterMatch.hasMatch()) {
            if (inSemester) {
                semesters.append(currentSemester);
            }

            currentSemester = SemesterPlan{};
            currentSemester.number = semesterMatch.captured(1).toInt();
            currentSemester.credits = semesterMatch.captured(2).toInt();
            inSemester = true;
            continue;
        }

        if (inSemester) {
            currentSemester.courses << line;
        }
    }

    if (inSemester) {
        semesters.append(currentSemester);
    }

    return semesters;
}

QStringList AdvisorDataStore::parseCsvRow(const QString &line)
{
    QStringList fields;
    QString current;
    bool inQuotes = false;

    for (int i = 0; i < line.size(); ++i) {
        const QChar ch = line.at(i);

        if (ch == '"') {
            if (inQuotes && i + 1 < line.size() && line.at(i + 1) == '"') {
                current += '"';
                ++i;
            } else {
                inQuotes = !inQuotes;
            }
            continue;
        }

        if (ch == ',' && !inQuotes) {
            fields << current;
            current.clear();
            continue;
        }

        current += ch;
    }

    fields << current;
    return fields;
}
