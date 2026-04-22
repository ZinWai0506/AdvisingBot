#include "mainwindow.h"

#include <algorithm>

#include <QButtonGroup>
#include <QComboBox>
#include <QFrame>
#include <QGraphicsDropShadowEffect>
#include <QGridLayout>
#include <QHBoxLayout>
#include <QLabel>
#include <QLayout>
#include <QLineEdit>
#include <QListWidget>
#include <QProgressBar>
#include <QPushButton>
#include <QScrollArea>
#include <QSignalBlocker>
#include <QStackedWidget>
#include <QTextBrowser>
#include <QVBoxLayout>
#include <QWidget>

namespace {

QString bulletListHtml(const QStringList &items)
{
    QString html = "<ul style='margin:0; padding-left:18px;'>";
    for (const QString &item : items) {
        html += "<li style='margin: 0 0 8px 0;'>" + item.toHtmlEscaped() + "</li>";
    }
    html += "</ul>";
    return html;
}

QString accentStyle(const QString &accent)
{
    if (accent == "teal") {
        return "background:#dff4ef; color:#125f57;";
    }
    if (accent == "amber") {
        return "background:#ffe6c8; color:#8a4a00;";
    }
    if (accent == "coral") {
        return "background:#ffd8ce; color:#8f3820;";
    }
    if (accent == "slate") {
        return "background:#dbe7ef; color:#244255;";
    }
    return "background:#ece7df; color:#5d4f42;";
}

QString semesterHeading(const SemesterPlan &semester)
{
    return QString("Semester %1").arg(semester.number);
}

} // namespace

MainWindow::MainWindow(QWidget *parent)
    : QMainWindow(parent)
{
    setWindowTitle("BMCC Advisor Studio");
    setMinimumSize(1440, 920);

    buildUi();
    applyTheme();

    populateMajorChoices();
    refreshAdvisingView();
    refreshClubList();
}

void MainWindow::buildUi()
{
    QWidget *root = new QWidget;
    root->setObjectName("root");
    setCentralWidget(root);

    QHBoxLayout *outerLayout = new QHBoxLayout(root);
    outerLayout->setContentsMargins(20, 20, 20, 20);
    outerLayout->setSpacing(20);

    QFrame *sidebar = createCardFrame("sidebar");
    sidebar->setFixedWidth(280);
    QVBoxLayout *sidebarLayout = new QVBoxLayout(sidebar);
    sidebarLayout->setContentsMargins(24, 28, 24, 28);
    sidebarLayout->setSpacing(18);

    QLabel *brandEyebrow = new QLabel("Qt redesign");
    brandEyebrow->setObjectName("brandEyebrow");
    QLabel *brandTitle = new QLabel("BMCC Advisor Studio");
    brandTitle->setObjectName("brandTitle");
    brandTitle->setWordWrap(true);
    QLabel *brandBody = new QLabel("A calmer dashboard for semester planning, support resources, and next steps.");
    brandBody->setObjectName("sidebarCopy");
    brandBody->setWordWrap(true);

    sidebarLayout->addWidget(brandEyebrow);
    sidebarLayout->addWidget(brandTitle);
    sidebarLayout->addWidget(brandBody);
    sidebarLayout->addSpacing(10);

    m_navGroup = new QButtonGroup(this);
    m_navGroup->setExclusive(true);

    const QStringList labels = {
        "Advising",
        "Clubs",
        "Financial Aid",
        "Campus",
        "Transfer"
    };

    for (int index = 0; index < labels.size(); ++index) {
        QPushButton *button = new QPushButton(labels.at(index));
        button->setObjectName("navButton");
        button->setCheckable(true);
        button->setCursor(Qt::PointingHandCursor);
        button->setMinimumHeight(50);
        if (index == 0) {
            button->setChecked(true);
        }
        m_navGroup->addButton(button, index);
        sidebarLayout->addWidget(button);
    }

    connect(m_navGroup, &QButtonGroup::idClicked, this, [this](int index) { m_pages->setCurrentIndex(index); });

    sidebarLayout->addStretch();

    QLabel *sourceLabel = new QLabel("Project data sources");
    sourceLabel->setObjectName("sidebarSection");
    m_sidebarStatus = new QLabel;
    m_sidebarStatus->setObjectName("sidebarStatus");
    m_sidebarStatus->setWordWrap(true);
    if (m_data.isValid()) {
        m_sidebarStatus->setText("Loaded local advisement text files and the Spring 2021 clubs CSV from the repo.");
    } else {
        m_sidebarStatus->setText("The repo data folders could not be located. The UI shell is ready, but the content source is missing.");
    }

    QLabel *sidebarFootnote = new QLabel("This new Qt shell keeps the original console project untouched and layers a polished desktop experience on top.");
    sidebarFootnote->setObjectName("sidebarCopy");
    sidebarFootnote->setWordWrap(true);

    sidebarLayout->addWidget(sourceLabel);
    sidebarLayout->addWidget(m_sidebarStatus);
    sidebarLayout->addWidget(sidebarFootnote);

    addShadow(sidebar, 42, 20);

    m_pages = new QStackedWidget;
    m_pages->addWidget(wrapScrollable(createAdvisingPage()));
    m_pages->addWidget(wrapScrollable(createClubsPage()));
    m_pages->addWidget(wrapScrollable(createFinancialAidPage()));
    m_pages->addWidget(wrapScrollable(createLocationsPage()));
    m_pages->addWidget(wrapScrollable(createTransferPage()));

    outerLayout->addWidget(sidebar);
    outerLayout->addWidget(m_pages, 1);
}

void MainWindow::applyTheme()
{
    setStyleSheet(R"(
        QWidget#root {
            background: qlineargradient(x1:0, y1:0, x2:1, y2:1,
                                        stop:0 #f4efe7,
                                        stop:0.45 #efe5d8,
                                        stop:1 #e8f0ef);
            color: #1e2a2f;
            font-family: "Avenir Next", "Gill Sans", "Trebuchet MS", sans-serif;
        }
        QScrollArea, QScrollArea > QWidget > QWidget {
            background: transparent;
            border: none;
        }
        QFrame#sidebar {
            background: qlineargradient(x1:0, y1:0, x2:0, y2:1,
                                        stop:0 #0e2b3a,
                                        stop:0.52 #174256,
                                        stop:1 #1b564f);
            border: 1px solid rgba(255, 255, 255, 0.08);
            border-radius: 28px;
        }
        QLabel#brandEyebrow {
            color: #ffd7a3;
            font-size: 12px;
            font-weight: 700;
            letter-spacing: 0.18em;
            text-transform: uppercase;
        }
        QLabel#brandTitle {
            color: #fff7ef;
            font-size: 30px;
            font-weight: 800;
        }
        QLabel#sidebarCopy, QLabel#sidebarStatus {
            color: rgba(248, 242, 235, 0.86);
            font-size: 14px;
            line-height: 1.45em;
        }
        QLabel#sidebarSection {
            color: #fff7ef;
            font-size: 14px;
            font-weight: 700;
            margin-top: 8px;
        }
        QPushButton#navButton {
            text-align: left;
            padding: 14px 16px;
            border-radius: 18px;
            border: 1px solid rgba(255, 255, 255, 0.06);
            background: rgba(255, 255, 255, 0.06);
            color: #eef7f2;
            font-size: 15px;
            font-weight: 600;
        }
        QPushButton#navButton:hover {
            background: rgba(255, 255, 255, 0.12);
        }
        QPushButton#navButton:checked {
            background: rgba(255, 213, 144, 0.16);
            border: 1px solid rgba(255, 213, 144, 0.4);
            color: #fff6e7;
        }
        QFrame#heroCard {
            background: qlineargradient(x1:0, y1:0, x2:1, y2:1,
                                        stop:0 #fff6e7,
                                        stop:0.55 #ffe9cf,
                                        stop:1 #f6d8c2);
            border-radius: 28px;
            border: 1px solid rgba(156, 105, 54, 0.16);
        }
        QFrame#panelCard, QFrame#statCard, QFrame#summaryCard {
            background: rgba(255, 250, 244, 0.88);
            border-radius: 24px;
            border: 1px solid rgba(120, 101, 80, 0.12);
        }
        QFrame#summaryCard {
            background: rgba(255, 247, 238, 0.94);
        }
        QFrame#statCard[tone="amber"] {
            border: 1px solid rgba(212, 125, 29, 0.28);
        }
        QFrame#statCard[tone="teal"] {
            border: 1px solid rgba(28, 128, 119, 0.28);
        }
        QFrame#statCard[tone="coral"] {
            border: 1px solid rgba(198, 87, 54, 0.24);
        }
        QFrame#statCard[tone="slate"] {
            border: 1px solid rgba(61, 90, 110, 0.24);
        }
        QLabel#heroEyebrow, QLabel#summaryEyebrow {
            color: #8b4f20;
            font-size: 12px;
            font-weight: 800;
            letter-spacing: 0.16em;
            text-transform: uppercase;
        }
        QLabel#heroTitle {
            color: #2b1f18;
            font-size: 34px;
            font-weight: 800;
        }
        QLabel#heroBody, QLabel#summaryBody, QLabel#infoBody {
            color: #53463b;
            font-size: 15px;
            line-height: 1.55em;
        }
        QLabel#sectionTitle {
            font-size: 22px;
            font-weight: 800;
            color: #22303a;
        }
        QLabel#sectionHint {
            font-size: 14px;
            color: #645a51;
        }
        QLabel#statValue {
            font-size: 28px;
            font-weight: 800;
            color: #19313c;
        }
        QLabel#statCaption {
            font-size: 13px;
            color: #6e655d;
            font-weight: 600;
        }
        QLabel#summaryTitle {
            font-size: 27px;
            font-weight: 800;
            color: #1c2830;
        }
        QLabel#noteLabel {
            font-size: 13px;
            color: #7f5a23;
            background: #fff0d5;
            border-radius: 12px;
            padding: 10px 12px;
        }
        QLabel#controlLabel {
            font-size: 13px;
            font-weight: 700;
            color: #5e554d;
        }
        QLabel#pillLabel {
            font-size: 12px;
            font-weight: 700;
            color: #6d6054;
        }
        QComboBox, QLineEdit {
            background: #fffdf9;
            border: 1px solid #d8c7b3;
            border-radius: 14px;
            padding: 10px 14px;
            font-size: 14px;
            color: #213038;
        }
        QComboBox:hover, QLineEdit:hover {
            border-color: #caa27d;
        }
        QProgressBar {
            border: none;
            background: #ecdfcf;
            border-radius: 9px;
            min-height: 18px;
            text-align: center;
            color: #5a4c3f;
        }
        QProgressBar::chunk {
            border-radius: 9px;
            background: qlineargradient(x1:0, y1:0, x2:1, y2:0,
                                        stop:0 #da6f2d,
                                        stop:1 #1f8b7e);
        }
        QListWidget {
            background: transparent;
            border: none;
            outline: none;
            padding: 0;
        }
        QListWidget::item {
            background: rgba(255, 251, 246, 0.9);
            border: 1px solid rgba(104, 87, 68, 0.12);
            border-radius: 16px;
            padding: 14px;
            margin-bottom: 10px;
            color: #24343d;
        }
        QListWidget::item:selected {
            background: #fff0db;
            border: 1px solid rgba(216, 114, 47, 0.3);
            color: #1f2b33;
        }
        QTextBrowser {
            background: transparent;
            border: none;
            font-size: 14px;
            color: #40352e;
        }
    )");
}

QWidget *MainWindow::createAdvisingPage()
{
    QWidget *page = new QWidget;
    QVBoxLayout *layout = new QVBoxLayout(page);
    layout->setContentsMargins(6, 6, 12, 20);
    layout->setSpacing(20);

    QFrame *hero = createCardFrame("heroCard");
    QVBoxLayout *heroLayout = new QVBoxLayout(hero);
    heroLayout->setContentsMargins(30, 28, 30, 28);
    heroLayout->setSpacing(10);

    QLabel *heroEyebrow = new QLabel("Semester planning");
    heroEyebrow->setObjectName("heroEyebrow");
    QLabel *heroTitle = new QLabel("Make the advising flow feel designed, not improvised.");
    heroTitle->setObjectName("heroTitle");
    heroTitle->setWordWrap(true);
    QLabel *heroBody = new QLabel("Pick your question, major, graduation pace, and semester. The dashboard remixes the original repo data into a cleaner playbook.");
    heroBody->setObjectName("heroBody");
    heroBody->setWordWrap(true);

    heroLayout->addWidget(heroEyebrow);
    heroLayout->addWidget(heroTitle);
    heroLayout->addWidget(heroBody);
    addShadow(hero, 46, 20);
    layout->addWidget(hero);

    QLabel *statsTitle = createSectionTitle("Program Snapshot");
    QLabel *statsHint = new QLabel("The cards below adapt as you change the advising filters.");
    statsHint->setObjectName("sectionHint");
    layout->addWidget(statsTitle);
    layout->addWidget(statsHint);

    QGridLayout *statsLayout = new QGridLayout;
    statsLayout->setHorizontalSpacing(16);
    statsLayout->setVerticalSpacing(16);
    statsLayout->addWidget(createStatCard(&m_statTotalCredits, "Degree credits", "amber"), 0, 0);
    statsLayout->addWidget(createStatCard(&m_statSemesterCount, "Semesters in plan", "teal"), 0, 1);
    statsLayout->addWidget(createStatCard(&m_statPace, "Graduation pace", "coral"), 0, 2);
    statsLayout->addWidget(createStatCard(&m_statRemaining, "Credits still ahead", "slate"), 0, 3);
    layout->addLayout(statsLayout);

    QFrame *controlsCard = createCardFrame();
    QVBoxLayout *controlsOuter = new QVBoxLayout(controlsCard);
    controlsOuter->setContentsMargins(24, 24, 24, 24);
    controlsOuter->setSpacing(16);

    QLabel *controlsTitle = createSectionTitle("Controls");
    controlsOuter->addWidget(controlsTitle);

    QGridLayout *controlsGrid = new QGridLayout;
    controlsGrid->setHorizontalSpacing(16);
    controlsGrid->setVerticalSpacing(12);

    auto addControl = [controlsGrid](int row, int column, const QString &labelText, QWidget *field) {
        QLabel *label = new QLabel(labelText);
        label->setObjectName("controlLabel");
        controlsGrid->addWidget(label, row, column);
        controlsGrid->addWidget(field, row + 1, column);
    };

    m_questionCombo = new QComboBox;
    m_questionCombo->addItem("Credits this semester", static_cast<int>(AdvisingQuestion::CreditsThisSemester));
    m_questionCombo->addItem("Classes to take", static_cast<int>(AdvisingQuestion::ClassesToTake));
    m_questionCombo->addItem("Remaining credits", static_cast<int>(AdvisingQuestion::RemainingCredits));
    m_questionCombo->addItem("DegreeWorks overview", static_cast<int>(AdvisingQuestion::DegreeWorks));

    m_majorCombo = new QComboBox;
    m_planCombo = new QComboBox;
    m_semesterCombo = new QComboBox;

    addControl(0, 0, "Question", m_questionCombo);
    addControl(0, 1, "Major", m_majorCombo);
    addControl(0, 2, "Plan", m_planCombo);
    addControl(0, 3, "Semester focus", m_semesterCombo);

    controlsOuter->addLayout(controlsGrid);
    addShadow(controlsCard);
    layout->addWidget(controlsCard);

    connect(m_majorCombo,
            QOverload<int>::of(&QComboBox::currentIndexChanged),
            this,
            [this](int) { refreshPlanChoices(); });
    connect(m_planCombo,
            QOverload<int>::of(&QComboBox::currentIndexChanged),
            this,
            [this](int) {
                refreshSemesterChoices();
                refreshAdvisingView();
            });
    connect(m_semesterCombo,
            QOverload<int>::of(&QComboBox::currentIndexChanged),
            this,
            [this](int) { refreshAdvisingView(); });
    connect(m_questionCombo,
            QOverload<int>::of(&QComboBox::currentIndexChanged),
            this,
            [this](int) { refreshAdvisingView(); });

    QFrame *summaryCard = createCardFrame("summaryCard");
    QVBoxLayout *summaryLayout = new QVBoxLayout(summaryCard);
    summaryLayout->setContentsMargins(24, 24, 24, 24);
    summaryLayout->setSpacing(12);

    m_summaryEyebrow = new QLabel("Recommendation");
    m_summaryEyebrow->setObjectName("summaryEyebrow");
    m_summaryTitle = new QLabel;
    m_summaryTitle->setObjectName("summaryTitle");
    m_summaryTitle->setWordWrap(true);
    m_summaryBody = new QLabel;
    m_summaryBody->setObjectName("summaryBody");
    m_summaryBody->setWordWrap(true);
    m_noteLabel = new QLabel;
    m_noteLabel->setObjectName("noteLabel");
    m_noteLabel->setWordWrap(true);
    m_progressBar = new QProgressBar;
    m_progressBar->setRange(0, 100);
    m_progressBar->setTextVisible(false);
    m_progressText = new QLabel;
    m_progressText->setObjectName("sectionHint");
    m_progressText->setWordWrap(true);

    summaryLayout->addWidget(m_summaryEyebrow);
    summaryLayout->addWidget(m_summaryTitle);
    summaryLayout->addWidget(m_summaryBody);
    summaryLayout->addWidget(m_noteLabel);
    summaryLayout->addWidget(m_progressBar);
    summaryLayout->addWidget(m_progressText);
    addShadow(summaryCard);
    layout->addWidget(summaryCard);

    QLabel *resultsTitle = createSectionTitle("Semester Breakdown");
    QLabel *resultsHint = new QLabel("Cards below are sourced from the checked-in text files under /advisement.");
    resultsHint->setObjectName("sectionHint");
    layout->addWidget(resultsTitle);
    layout->addWidget(resultsHint);

    QWidget *resultsHost = new QWidget;
    m_resultsLayout = new QVBoxLayout(resultsHost);
    m_resultsLayout->setContentsMargins(0, 0, 0, 0);
    m_resultsLayout->setSpacing(16);
    layout->addWidget(resultsHost);
    layout->addStretch();

    return page;
}

QWidget *MainWindow::createClubsPage()
{
    QWidget *page = new QWidget;
    QVBoxLayout *layout = new QVBoxLayout(page);
    layout->setContentsMargins(6, 6, 12, 20);
    layout->setSpacing(20);

    QFrame *hero = createCardFrame("heroCard");
    QVBoxLayout *heroLayout = new QVBoxLayout(hero);
    heroLayout->setContentsMargins(30, 28, 30, 28);
    heroLayout->setSpacing(10);

    QLabel *heroEyebrow = new QLabel("Campus life");
    heroEyebrow->setObjectName("heroEyebrow");
    QLabel *heroTitle = new QLabel("Browse clubs with a proper explorer view.");
    heroTitle->setObjectName("heroTitle");
    heroTitle->setWordWrap(true);
    QLabel *heroBody = new QLabel("The club data in this repo comes from a Spring 2021 CSV. You can search the list, read descriptions, and jump to signup links when they exist.");
    heroBody->setObjectName("heroBody");
    heroBody->setWordWrap(true);
    heroLayout->addWidget(heroEyebrow);
    heroLayout->addWidget(heroTitle);
    heroLayout->addWidget(heroBody);
    addShadow(hero, 46, 20);
    layout->addWidget(hero);

    QFrame *explorerCard = createCardFrame();
    QHBoxLayout *explorerLayout = new QHBoxLayout(explorerCard);
    explorerLayout->setContentsMargins(24, 24, 24, 24);
    explorerLayout->setSpacing(20);

    QFrame *listPanel = createCardFrame();
    QVBoxLayout *listLayout = new QVBoxLayout(listPanel);
    listLayout->setContentsMargins(20, 20, 20, 20);
    listLayout->setSpacing(12);

    QLabel *listTitle = createSectionTitle("Club Directory");
    QLabel *listHint = new QLabel("Filter by club name, description, or keywords.");
    listHint->setObjectName("sectionHint");
    m_clubSearch = new QLineEdit;
    m_clubSearch->setPlaceholderText("Search clubs...");
    m_clubCountLabel = new QLabel;
    m_clubCountLabel->setObjectName("pillLabel");
    m_clubList = new QListWidget;
    m_clubList->setMinimumWidth(320);
    m_clubList->setMinimumHeight(500);

    listLayout->addWidget(listTitle);
    listLayout->addWidget(listHint);
    listLayout->addWidget(m_clubSearch);
    listLayout->addWidget(m_clubCountLabel);
    listLayout->addWidget(m_clubList, 1);

    QFrame *detailsPanel = createCardFrame();
    QVBoxLayout *detailsLayout = new QVBoxLayout(detailsPanel);
    detailsLayout->setContentsMargins(20, 20, 20, 20);
    detailsLayout->setSpacing(12);

    QLabel *detailsTitle = createSectionTitle("Club Details");
    QLabel *detailsHint = new QLabel("Select a club on the left to see its mission, contact info, and any signup link found in the source file.");
    detailsHint->setObjectName("sectionHint");
    m_clubDetails = new QTextBrowser;
    m_clubDetails->setOpenExternalLinks(true);
    m_clubDetails->setMinimumHeight(500);

    detailsLayout->addWidget(detailsTitle);
    detailsLayout->addWidget(detailsHint);
    detailsLayout->addWidget(m_clubDetails, 1);

    explorerLayout->addWidget(listPanel, 4);
    explorerLayout->addWidget(detailsPanel, 5);

    addShadow(explorerCard);
    addShadow(listPanel, 24, 10);
    addShadow(detailsPanel, 24, 10);
    layout->addWidget(explorerCard);
    layout->addStretch();

    connect(m_clubSearch, &QLineEdit::textChanged, this, [this](const QString &) { refreshClubList(); });
    connect(m_clubList, &QListWidget::currentRowChanged, this, [this](int row) { updateClubDetails(row); });

    return page;
}

QWidget *MainWindow::createFinancialAidPage()
{
    QWidget *page = new QWidget;
    QVBoxLayout *layout = new QVBoxLayout(page);
    layout->setContentsMargins(6, 6, 12, 20);
    layout->setSpacing(20);

    QFrame *hero = createCardFrame("heroCard");
    QVBoxLayout *heroLayout = new QVBoxLayout(hero);
    heroLayout->setContentsMargins(30, 28, 30, 28);
    heroLayout->setSpacing(10);

    QLabel *heroEyebrow = new QLabel("Funding");
    heroEyebrow->setObjectName("heroEyebrow");
    QLabel *heroTitle = new QLabel("Turn the financial aid answers into readable support cards.");
    heroTitle->setObjectName("heroTitle");
    heroTitle->setWordWrap(true);
    QLabel *heroBody = new QLabel("The original console app had short snippets. This page reshapes them into cards so the information feels more trustworthy and easier to scan.");
    heroBody->setObjectName("heroBody");
    heroBody->setWordWrap(true);
    heroLayout->addWidget(heroEyebrow);
    heroLayout->addWidget(heroTitle);
    heroLayout->addWidget(heroBody);
    addShadow(hero, 46, 20);
    layout->addWidget(hero);

    QLabel *sectionTitle = createSectionTitle("Financial Aid Guide");
    QLabel *sectionHint = new QLabel("Links point to public BMCC or federal aid pages where the original repo implied follow-up actions.");
    sectionHint->setObjectName("sectionHint");
    layout->addWidget(sectionTitle);
    layout->addWidget(sectionHint);

    QGridLayout *grid = new QGridLayout;
    grid->setHorizontalSpacing(16);
    grid->setVerticalSpacing(16);

    const QVector<InfoCard> cards = m_data.financialAidCards();
    const QStringList accents = {"amber", "teal", "coral", "slate", "amber"};
    for (int i = 0; i < cards.size(); ++i) {
        const InfoCard &card = cards.at(i);
        grid->addWidget(createInfoCard(card.title,
                                       card.body,
                                       accents.at(i % accents.size()),
                                       card.linkLabel,
                                       card.linkUrl),
                        i / 2,
                        i % 2);
    }

    layout->addLayout(grid);
    layout->addStretch();
    return page;
}

QWidget *MainWindow::createLocationsPage()
{
    QWidget *page = new QWidget;
    QVBoxLayout *layout = new QVBoxLayout(page);
    layout->setContentsMargins(6, 6, 12, 20);
    layout->setSpacing(20);

    QFrame *hero = createCardFrame("heroCard");
    QVBoxLayout *heroLayout = new QVBoxLayout(hero);
    heroLayout->setContentsMargins(30, 28, 30, 28);
    heroLayout->setSpacing(10);

    QLabel *heroEyebrow = new QLabel("Campus map");
    heroEyebrow->setObjectName("heroEyebrow");
    QLabel *heroTitle = new QLabel("Give each BMCC location its own visual identity.");
    heroTitle->setObjectName("heroTitle");
    heroTitle->setWordWrap(true);
    QLabel *heroBody = new QLabel("Instead of one-line console output, these cards frame each building as a place a student might actually need to remember.");
    heroBody->setObjectName("heroBody");
    heroBody->setWordWrap(true);
    heroLayout->addWidget(heroEyebrow);
    heroLayout->addWidget(heroTitle);
    heroLayout->addWidget(heroBody);
    addShadow(hero, 46, 20);
    layout->addWidget(hero);

    QLabel *sectionTitle = createSectionTitle("Building Highlights");
    layout->addWidget(sectionTitle);

    QGridLayout *grid = new QGridLayout;
    grid->setHorizontalSpacing(16);
    grid->setVerticalSpacing(16);

    const QVector<CampusLocationInfo> locations = m_data.campusLocations();
    const QStringList accents = {"teal", "amber", "coral"};
    for (int i = 0; i < locations.size(); ++i) {
        const CampusLocationInfo &location = locations.at(i);
        const QString body = location.address + "\n\n" + location.detail;
        grid->addWidget(createInfoCard(location.name, body, accents.at(i % accents.size())), 0, i);
    }

    layout->addLayout(grid);
    layout->addStretch();
    return page;
}

QWidget *MainWindow::createTransferPage()
{
    QWidget *page = new QWidget;
    QVBoxLayout *layout = new QVBoxLayout(page);
    layout->setContentsMargins(6, 6, 12, 20);
    layout->setSpacing(20);

    QFrame *hero = createCardFrame("heroCard");
    QVBoxLayout *heroLayout = new QVBoxLayout(hero);
    heroLayout->setContentsMargins(30, 28, 30, 28);
    heroLayout->setSpacing(10);

    QLabel *heroEyebrow = new QLabel("Next step");
    heroEyebrow->setObjectName("heroEyebrow");
    QLabel *heroTitle = new QLabel("Shape transfer advice into a path instead of a paragraph.");
    heroTitle->setObjectName("heroTitle");
    heroTitle->setWordWrap(true);
    QLabel *heroBody = new QLabel("This view combines destination ideas, preparation steps, and transfer center contact info into one place.");
    heroBody->setObjectName("heroBody");
    heroBody->setWordWrap(true);
    heroLayout->addWidget(heroEyebrow);
    heroLayout->addWidget(heroTitle);
    heroLayout->addWidget(heroBody);
    addShadow(hero, 46, 20);
    layout->addWidget(hero);

    QHBoxLayout *row = new QHBoxLayout;
    row->setSpacing(16);

    row->addWidget(createInfoCard("Popular destinations",
                                  bulletListHtml(m_data.transferDestinations()),
                                  "teal"),
                   1);
    row->addWidget(createInfoCard("Transfer prep checklist",
                                  bulletListHtml(m_data.transferChecklist()),
                                  "amber"),
                   1);

    layout->addLayout(row);
    layout->addWidget(createInfoCard("Transfer center contact",
                                     m_data.transferContact(),
                                     "coral",
                                     "Open BMCC transfer page",
                                     "https://www.bmcc.cuny.edu/transfer/"));
    layout->addStretch();
    return page;
}

QScrollArea *MainWindow::wrapScrollable(QWidget *content) const
{
    QScrollArea *scrollArea = new QScrollArea;
    scrollArea->setWidgetResizable(true);
    scrollArea->setFrameShape(QFrame::NoFrame);
    scrollArea->setHorizontalScrollBarPolicy(Qt::ScrollBarAlwaysOff);
    scrollArea->setWidget(content);
    return scrollArea;
}

QFrame *MainWindow::createCardFrame(const QString &objectName) const
{
    QFrame *frame = new QFrame;
    frame->setObjectName(objectName);
    frame->setFrameShape(QFrame::NoFrame);
    return frame;
}

QFrame *MainWindow::createStatCard(QLabel **valueLabel, const QString &caption, const QString &tone) const
{
    QFrame *card = createCardFrame("statCard");
    card->setProperty("tone", tone);
    QVBoxLayout *layout = new QVBoxLayout(card);
    layout->setContentsMargins(22, 20, 22, 20);
    layout->setSpacing(6);

    QLabel *value = new QLabel("--");
    value->setObjectName("statValue");
    QLabel *captionLabel = new QLabel(caption);
    captionLabel->setObjectName("statCaption");
    captionLabel->setWordWrap(true);

    layout->addWidget(value);
    layout->addWidget(captionLabel);

    addShadow(card, 26, 10);
    if (valueLabel != nullptr) {
        *valueLabel = value;
    }
    return card;
}

QFrame *MainWindow::createInfoCard(const QString &title,
                                   const QString &body,
                                   const QString &accent,
                                   const QString &linkLabel,
                                   const QString &linkUrl) const
{
    QFrame *card = createCardFrame();
    QVBoxLayout *layout = new QVBoxLayout(card);
    layout->setContentsMargins(22, 20, 22, 20);
    layout->setSpacing(12);

    QLabel *chip = new QLabel(accent.toUpper());
    chip->setObjectName("pillLabel");
    chip->setStyleSheet(QString("padding: 6px 10px; border-radius: 999px; ") + accentStyle(accent));

    QLabel *titleLabel = new QLabel(title);
    titleLabel->setObjectName("sectionTitle");
    titleLabel->setWordWrap(true);

    QLabel *bodyLabel = new QLabel;
    bodyLabel->setObjectName("infoBody");
    bodyLabel->setWordWrap(true);
    if (body.contains("<ul") || body.contains("<a href")) {
        bodyLabel->setTextFormat(Qt::RichText);
        bodyLabel->setText(body);
    } else {
        bodyLabel->setText(body);
    }

    layout->addWidget(chip, 0, Qt::AlignLeft);
    layout->addWidget(titleLabel);
    layout->addWidget(bodyLabel);

    if (!linkLabel.isEmpty() && !linkUrl.isEmpty()) {
        QLabel *link = new QLabel(QString("<a href=\"%1\">%2</a>")
                                      .arg(linkUrl.toHtmlEscaped(), linkLabel.toHtmlEscaped()));
        link->setOpenExternalLinks(true);
        link->setObjectName("infoBody");
        layout->addWidget(link);
    }

    addShadow(card, 26, 10);
    return card;
}

QLabel *MainWindow::createSectionTitle(const QString &text) const
{
    QLabel *label = new QLabel(text);
    label->setObjectName("sectionTitle");
    label->setWordWrap(true);
    return label;
}

void MainWindow::addShadow(QWidget *widget, int blurRadius, int offsetY) const
{
    auto *shadow = new QGraphicsDropShadowEffect(widget);
    shadow->setBlurRadius(blurRadius);
    shadow->setOffset(0, offsetY);
    shadow->setColor(QColor(45, 36, 26, 28));
    widget->setGraphicsEffect(shadow);
}

void MainWindow::clearLayout(QLayout *layout) const
{
    if (layout == nullptr) {
        return;
    }

    while (QLayoutItem *item = layout->takeAt(0)) {
        if (item->layout() != nullptr) {
            clearLayout(item->layout());
            delete item->layout();
        }
        if (item->widget() != nullptr) {
            delete item->widget();
        }
        delete item;
    }
}

QString MainWindow::currentMajorCode() const
{
    return m_majorCombo->currentData().toString();
}

int MainWindow::currentPlanYears() const
{
    return m_planCombo->currentData().toInt();
}

int MainWindow::currentSemesterNumber() const
{
    return m_semesterCombo->currentData().toInt();
}

MainWindow::AdvisingQuestion MainWindow::currentQuestion() const
{
    return static_cast<AdvisingQuestion>(m_questionCombo->currentData().toInt());
}

void MainWindow::populateMajorChoices()
{
    QSignalBlocker blocker(m_majorCombo);
    m_majorCombo->clear();

    const QStringList majors = m_data.availableMajors();
    for (const QString &majorCode : majors) {
        m_majorCombo->addItem(QString("%1 - %2").arg(majorCode, m_data.majorName(majorCode)), majorCode);
    }

    refreshPlanChoices();
}

void MainWindow::refreshPlanChoices()
{
    QSignalBlocker blocker(m_planCombo);
    m_planCombo->clear();

    const QVector<int> plans = m_data.availablePlans(currentMajorCode());
    for (int years : plans) {
        m_planCombo->addItem(QString("%1 Year Plan").arg(years), years);
    }

    refreshSemesterChoices();
}

void MainWindow::refreshSemesterChoices()
{
    QSignalBlocker blocker(m_semesterCombo);
    m_semesterCombo->clear();

    const ProgramPlan plan = m_data.program(currentMajorCode(), currentPlanYears());
    for (const SemesterPlan &semester : plan.recommendedSemesters) {
        m_semesterCombo->addItem(QString("Semester %1").arg(semester.number), semester.number);
    }
}

void MainWindow::refreshAdvisingView()
{
    clearLayout(m_resultsLayout);

    if (!m_data.isValid()) {
        m_summaryEyebrow->setText("Data source");
        m_summaryTitle->setText("The repo data folders could not be found.");
        m_summaryBody->setText("Once the advisement and features directories are available, this page will populate automatically.");
        m_noteLabel->hide();
        m_progressBar->setValue(0);
        m_progressText->setText("No local dataset loaded.");
        m_statTotalCredits->setText("--");
        m_statSemesterCount->setText("--");
        m_statPace->setText("--");
        m_statRemaining->setText("--");
        return;
    }

    const ProgramPlan plan = m_data.program(currentMajorCode(), currentPlanYears());
    if (plan.majorCode.isEmpty() || plan.recommendedSemesters.isEmpty()) {
        m_summaryEyebrow->setText("Recommendation");
        m_summaryTitle->setText("This major or plan is not available in the repo.");
        m_summaryBody->setText("Try a different combination. CIS currently only has a 2-year plan in the original project files.");
        m_noteLabel->hide();
        m_progressBar->setValue(0);
        m_progressText->setText("No semester data available.");
        m_statTotalCredits->setText("--");
        m_statSemesterCount->setText("--");
        m_statPace->setText("--");
        m_statRemaining->setText("--");
        return;
    }

    int selectedSemesterNumber = currentSemesterNumber();
    if (selectedSemesterNumber <= 0) {
        selectedSemesterNumber = 1;
    }
    if (selectedSemesterNumber > plan.recommendedSemesters.size()) {
        selectedSemesterNumber = plan.recommendedSemesters.size();
    }

    const SemesterPlan activeSemester = plan.recommendedSemesters.at(selectedSemesterNumber - 1);
    const int completedBefore = plan.completedCreditsBeforeSemester(selectedSemesterNumber);
    const int remaining = std::max(plan.totalCredits - completedBefore, 0);
    const int progressPercent = plan.totalCredits > 0 ? (completedBefore * 100) / plan.totalCredits : 0;

    m_statTotalCredits->setText(QString::number(plan.totalCredits));
    m_statSemesterCount->setText(QString::number(plan.recommendedSemesters.size()));
    m_statPace->setText(QString("%1-year pace").arg(plan.years));
    m_statRemaining->setText(QString("%1 left").arg(remaining));

    m_progressBar->setValue(progressPercent);
    m_progressText->setText(QString("%1 of %2 credits are completed before Semester %3 begins.")
                                .arg(completedBefore)
                                .arg(plan.totalCredits)
                                .arg(selectedSemesterNumber));

    const bool showWritingIntensiveNote = selectedSemesterNumber == 1
                                          && currentQuestion() != AdvisingQuestion::DegreeWorks;
    if (showWritingIntensiveNote) {
        m_noteLabel->setText("During the program, the original advisor bot reminds students to take at least one Writing Intensive course.");
        m_noteLabel->show();
    } else {
        m_noteLabel->hide();
    }

    QVector<SemesterPlan> results;

    switch (currentQuestion()) {
    case AdvisingQuestion::CreditsThisSemester:
        m_summaryEyebrow->setText("Credits this semester");
        m_summaryTitle->setText(QString("Take %1 credits in %2")
                                    .arg(activeSemester.credits)
                                    .arg(semesterHeading(activeSemester)));
        m_summaryBody->setText(QString("For %1 on the %2-year plan, this is the semester load recommended in the repo's advising files.")
                                   .arg(plan.majorName)
                                   .arg(plan.years));
        results.append(activeSemester);
        break;

    case AdvisingQuestion::ClassesToTake:
        m_summaryEyebrow->setText("Classes to take");
        m_summaryTitle->setText(QString("%1 course lineup").arg(semesterHeading(activeSemester)));
        m_summaryBody->setText(QString("This list comes directly from the semester file used by the original console advisor for %1.")
                                   .arg(plan.majorCode));
        results.append(activeSemester);
        break;

    case AdvisingQuestion::RemainingCredits:
        m_summaryEyebrow->setText("Remaining credits");
        m_summaryTitle->setText(QString("%1 credits still remain").arg(remaining));
        m_summaryBody->setText(QString("This matches the original project logic: it subtracts earlier semesters from the total degree credits, then shows the roadmap ahead from Semester %1.")
                                   .arg(selectedSemesterNumber));
        for (const SemesterPlan &semester : plan.recommendedSemesters) {
            if (semester.number >= selectedSemesterNumber) {
                results.append(semester);
            }
        }
        break;

    case AdvisingQuestion::DegreeWorks:
        m_summaryEyebrow->setText("DegreeWorks overview");
        m_summaryTitle->setText(QString("%1-credit degree outline").arg(plan.totalCredits));
        m_summaryBody->setText(QString("This full sequence is pulled from the checked-in DegreeWorks file for %1. The semester selector stays active as a progress checkpoint, while the full path remains visible below.")
                                   .arg(plan.majorName));
        results = plan.degreeWorksSemesters;
        break;
    }

    if (results.isEmpty()) {
        QLabel *emptyLabel = new QLabel("No semester cards are available for this combination yet.");
        emptyLabel->setObjectName("sectionHint");
        emptyLabel->setWordWrap(true);
        m_resultsLayout->addWidget(emptyLabel);
        return;
    }

    for (const SemesterPlan &semester : results) {
        const bool isFocusSemester = semester.number == selectedSemesterNumber;
        QString title = semesterHeading(semester) + QString("  |  %1 credits").arg(semester.credits);
        if (isFocusSemester) {
            title += "  |  Focus";
        }

        QString body = bulletListHtml(semester.courses);
        QString accent = isFocusSemester ? "teal" : "amber";
        m_resultsLayout->addWidget(createInfoCard(title,
                                                  body,
                                                  accent));
    }

    m_resultsLayout->addStretch();
}

void MainWindow::refreshClubList()
{
    m_filteredClubs.clear();
    m_clubList->clear();

    const QString filter = m_clubSearch->text().trimmed().toLower();
    const QVector<ClubInfo> clubs = m_data.clubs();

    for (const ClubInfo &club : clubs) {
        const QString haystack = QString("%1 %2 %3 %4")
                                     .arg(club.name, club.description, club.social, club.email)
                                     .toLower();
        if (filter.isEmpty() || haystack.contains(filter)) {
            m_filteredClubs.append(club);
        }
    }

    for (const ClubInfo &club : m_filteredClubs) {
        m_clubList->addItem(club.name);
    }

    m_clubCountLabel->setText(QString("%1 clubs shown").arg(m_filteredClubs.size()));

    if (m_filteredClubs.isEmpty()) {
        m_clubDetails->setHtml("<p>No clubs match the current search.</p>");
        return;
    }

    m_clubList->setCurrentRow(0);
}

void MainWindow::updateClubDetails(int row)
{
    if (row < 0 || row >= m_filteredClubs.size()) {
        m_clubDetails->clear();
        return;
    }

    const ClubInfo &club = m_filteredClubs.at(row);

    QString html;
    html += "<h2 style='margin-top:0; color:#1e2d35;'>" + club.name.toHtmlEscaped() + "</h2>";
    html += "<p>" + club.description.toHtmlEscaped() + "</p>";

    if (!club.social.isEmpty()) {
        html += "<p><b>Social / public notes:</b><br>" + club.social.toHtmlEscaped() + "</p>";
    }
    if (!club.email.isEmpty()) {
        html += "<p><b>Email:</b> <a href='mailto:" + club.email.toHtmlEscaped() + "'>" + club.email.toHtmlEscaped() + "</a></p>";
    }
    if (!club.signupLink.isEmpty()) {
        html += "<p><b>Signup:</b> <a href='" + club.signupLink.toHtmlEscaped() + "'>" + club.signupLink.toHtmlEscaped() + "</a></p>";
    }

    html += "<p style='color:#6c6258;'><i>Source: features/Spring 2021 Club & SGA Information - Sheet1.csv</i></p>";
    m_clubDetails->setHtml(html);
}
