#pragma once

#include <QMainWindow>
#include <QVector>

#include "advisordata.h"

class QButtonGroup;
class QComboBox;
class QFrame;
class QGridLayout;
class QLabel;
class QLayout;
class QLineEdit;
class QListWidget;
class QProgressBar;
class QPushButton;
class QScrollArea;
class QStackedWidget;
class QTextBrowser;
class QVBoxLayout;
class QWidget;

class MainWindow : public QMainWindow {
public:
    explicit MainWindow(QWidget *parent = nullptr);

private:
    enum class AdvisingQuestion {
        CreditsThisSemester = 0,
        ClassesToTake = 1,
        RemainingCredits = 2,
        DegreeWorks = 3
    };

    AdvisorDataStore m_data;
    QVector<ClubInfo> m_filteredClubs;

    QStackedWidget *m_pages = nullptr;
    QButtonGroup *m_navGroup = nullptr;
    QLabel *m_sidebarStatus = nullptr;

    QComboBox *m_questionCombo = nullptr;
    QComboBox *m_majorCombo = nullptr;
    QComboBox *m_planCombo = nullptr;
    QComboBox *m_semesterCombo = nullptr;
    QLabel *m_summaryEyebrow = nullptr;
    QLabel *m_summaryTitle = nullptr;
    QLabel *m_summaryBody = nullptr;
    QLabel *m_noteLabel = nullptr;
    QLabel *m_statTotalCredits = nullptr;
    QLabel *m_statSemesterCount = nullptr;
    QLabel *m_statPace = nullptr;
    QLabel *m_statRemaining = nullptr;
    QProgressBar *m_progressBar = nullptr;
    QLabel *m_progressText = nullptr;
    QVBoxLayout *m_resultsLayout = nullptr;

    QLineEdit *m_clubSearch = nullptr;
    QLabel *m_clubCountLabel = nullptr;
    QListWidget *m_clubList = nullptr;
    QTextBrowser *m_clubDetails = nullptr;

    void buildUi();
    void applyTheme();

    QWidget *createAdvisingPage();
    QWidget *createClubsPage();
    QWidget *createFinancialAidPage();
    QWidget *createLocationsPage();
    QWidget *createTransferPage();
    QScrollArea *wrapScrollable(QWidget *content) const;

    QFrame *createCardFrame(const QString &objectName = "panelCard") const;
    QFrame *createStatCard(QLabel **valueLabel, const QString &caption, const QString &tone) const;
    QFrame *createInfoCard(const QString &title,
                           const QString &body,
                           const QString &accent,
                           const QString &linkLabel = QString(),
                           const QString &linkUrl = QString()) const;
    QLabel *createSectionTitle(const QString &text) const;

    void addShadow(QWidget *widget, int blurRadius = 36, int offsetY = 16) const;
    void clearLayout(QLayout *layout) const;

    QString currentMajorCode() const;
    int currentPlanYears() const;
    int currentSemesterNumber() const;
    AdvisingQuestion currentQuestion() const;

    void populateMajorChoices();
    void refreshPlanChoices();
    void refreshSemesterChoices();
    void refreshAdvisingView();

    void refreshClubList();
    void updateClubDetails(int row);
};
