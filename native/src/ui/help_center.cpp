#include "ui/help_center.h"

#include "i18n/i18n_service.h"
#include "ui/fluent_controls.h"

#include <QAction>
#include <QDesktopServices>
#include <QDialogButtonBox>
#include <QHBoxLayout>
#include <QKeySequence>
#include <QListWidget>
#include <QMainWindow>
#include <QMenuBar>
#include <QPushButton>
#include <QTabWidget>
#include <QTextBrowser>
#include <QUrl>
#include <QVBoxLayout>
#include <iterator>

namespace bf {
namespace {
constexpr auto kSupportEmail = "979782334@qq.com";
constexpr auto kIssueTracker = "https://github.com/boundfree/boundfree-community/issues";
constexpr auto kGuide = "app.help.guide";
constexpr auto kAbout = "app.help.about";

struct Topic {
    const char* title;
    const char* body;
};
constexpr Topic topics[] = {
    {"app.help.topic.files", "app.help.body.files"},
    {"app.help.topic.waveform", "app.help.body.waveform"},
    {"app.help.topic.channels", "app.help.body.channels"},
    {"app.help.topic.analysis", "app.help.body.analysis"},
    {"app.marker.panel", "app.help.body.markers"},
    {"app.help.topic.device", "app.help.body.device"},
    {"app.help.topic.export", "app.help.body.export"},
    {"app.video.panel", "app.help.body.video"},
    {"app.help.topic.interface", "app.help.body.interface"},
};

QString heading(const QString& text) {
    return QStringLiteral("<h2>%1</h2>").arg(text.toHtmlEscaped());
}

QString paragraphs(const QString& text) {
    QString html;
    for (const auto& paragraph : text.split("\n", Qt::SkipEmptyParts))
        html += QStringLiteral("<p>%1</p>").arg(paragraph.toHtmlEscaped());
    return html;
}

QString link(const QString& url, const QString& name) {
    return QStringLiteral("<a href=\"%1\">%2</a>").arg(url.toHtmlEscaped(), name.toHtmlEscaped());
}
}  // namespace

QMenu* HelpCenter::installMenu(QMainWindow* window, I18nService* i18n, const VersionInfo& version) {
    auto* menu = new fluent::menus_toolbars::FluentMenu(QString(), window->menuBar());
    menu->setObjectName("eegHelpMenu");
    window->menuBar()->addMenu(menu);
    auto* guide = menu->addAction(QString());
    guide->setObjectName("eegHelpGuide");
    guide->setShortcuts(QKeySequence::HelpContents);
    auto* about = menu->addAction(QString());
    about->setObjectName("eegHelpAbout");
    const auto retranslateMenu = [=] {
        const auto title = i18n->text("app.menu.help");
        menu->setTitle(title);
        menu->menuAction()->setText(title);
        guide->setText(i18n->text(kGuide));
        about->setText(i18n->text(kAbout));
    };
    connect(i18n, &I18nService::languageChanged, menu, retranslateMenu);
    retranslateMenu();
    const auto openPage = [=](int page) {
        auto* center = window->findChild<HelpCenter*>();
        if (!center) center = new HelpCenter(i18n, version, window);
        center->showPage(page);
    };
    connect(guide, &QAction::triggered, window, [=] { openPage(0); });
    connect(about, &QAction::triggered, window, [=] { openPage(1); });
    return menu;
}

HelpCenter::HelpCenter(I18nService* i18n, const VersionInfo& version, QWidget* parent)
    : QDialog(parent), i18n_(i18n), version_(version), tabs_(new QTabWidget(this)),
      topics_(new QListWidget(this)), article_(new QTextBrowser(this)), about_(new QTextBrowser(this)) {
    setObjectName("eegHelpCenter");
    setAttribute(Qt::WA_WindowPropagation);
    resize(760, 500);
    topics_->setObjectName("eegHelpTopics");
    topics_->setWordWrap(true);
    topics_->setHorizontalScrollBarPolicy(Qt::ScrollBarAlwaysOff);
    topics_->setFixedWidth(188);
    topics_->setFont(workbenchFont());
    topics_->setSpacing(2);
    article_->setObjectName("eegHelpArticle");
    about_->setObjectName("eegHelpAboutText");
    for (auto* browser : {article_, about_}) {
        browser->setFont(workbenchFont());
        browser->setOpenLinks(false);
        browser->document()->setDocumentMargin(16);
    }
    const auto emailUrl = QUrl(QStringLiteral("mailto:") + QString::fromLatin1(kSupportEmail));
    const auto issuesUrl = QUrl(QString::fromLatin1(kIssueTracker));
    connect(about_, &QTextBrowser::anchorClicked, this, [emailUrl, issuesUrl](const QUrl& url) {
        if (url == emailUrl || url == issuesUrl) QDesktopServices::openUrl(url);
    });
    for (const auto& topic : topics) topics_->addItem(i18n_->text(topic.title));
    auto* guidePage = new QWidget(tabs_);
    auto* guideLayout = new QHBoxLayout(guidePage);
    guideLayout->setContentsMargins(8, 8, 8, 8);
    guideLayout->addWidget(topics_);
    guideLayout->addWidget(article_, 1);
    tabs_->setObjectName("eegHelpPages");
    tabs_->addTab(guidePage, QString());
    tabs_->addTab(about_, QString());

    auto* layout = new QVBoxLayout(this);
    layout->addWidget(tabs_, 1);
    auto* buttons = new QDialogButtonBox(this);
    close_ = new ActionButton(buttons);
    close_->setObjectName("eegHelpClose");
    buttons->addButton(close_, QDialogButtonBox::RejectRole);
    layout->addWidget(buttons);
    connect(buttons, &QDialogButtonBox::rejected, this, &QDialog::reject);
    connect(topics_, &QListWidget::currentRowChanged, this, &HelpCenter::showTopic);
    connect(i18n_, &I18nService::languageChanged, this, &HelpCenter::retranslateUi);
    topics_->setCurrentRow(0);
    refreshTheme();
}

void HelpCenter::refreshTheme() {
    const auto colors = surfaceColors();
    topics_->setStyleSheet(QStringLiteral(
        "QListWidget#eegHelpTopics { padding: 5px; border: 1px solid %1;"
        " border-radius: 8px; background: %2; color: %3; }"
        "QListWidget#eegHelpTopics::item { padding: 5px 8px; border-radius: 5px; }"
        "QListWidget#eegHelpTopics::item:selected { background: %4; color: %5; }")
        .arg(colors.strokeDefault.name(), colors.controlDefault.name(), colors.textPrimary.name(),
             colors.accentDefault.name(), colors.textOnAccent.name()));
    for (auto* browser : {article_, about_}) {
        browser->setStyleSheet(QStringLiteral(
            "QTextBrowser { border: 1px solid %1; border-radius: 8px; background: %2; color: %3; }")
            .arg(colors.strokeDefault.name(), colors.controlDefault.name(), colors.textPrimary.name()));
        browser->document()->setDefaultStyleSheet(QStringLiteral("body { color: %1; } a { color: %2; }")
            .arg(colors.textPrimary.name(), colors.accentDefault.name()));
    }
    retranslateUi();
}

void HelpCenter::showPage(int index) {
    tabs_->setCurrentIndex(index);
    show();
    raise();
    activateWindow();
    if (index == 0) topics_->setFocus();
    else about_->setFocus();
}

void HelpCenter::showTopic(int row) {
    if (row < 0 || row >= static_cast<int>(std::size(topics))) return;
    article_->setHtml(heading(i18n_->text(topics[row].title)) + paragraphs(i18n_->text(topics[row].body)));
}

void HelpCenter::retranslateUi() {
    article_->document()->setDefaultFont(article_->font());
    about_->document()->setDefaultFont(about_->font());
    setWindowTitle(i18n_->text("app.menu.help"));
    tabs_->setTabText(0, i18n_->text(kGuide));
    tabs_->setTabText(1, i18n_->text(kAbout));
    topics_->setAccessibleName(i18n_->text(kGuide));
    article_->setAccessibleName(i18n_->text(kGuide));
    about_->setAccessibleName(i18n_->text(kAbout));
    close_->setText(i18n_->text("app.help.close"));
    for (int i = 0; i < topics_->count(); ++i) topics_->item(i)->setText(i18n_->text(topics[i].title));
    showTopic(topics_->currentRow());

    const auto product = version_.productName.isEmpty() ? QStringLiteral("BoundFree-EEG/ECoG") : version_.productName;
    const auto email = QString::fromLatin1(kSupportEmail);
    about_->setHtml(
        heading(product) + paragraphs(i18n_->text("app.help.version", {{"version", version_.version}}))
        + paragraphs(i18n_->text("app.help.description"))
        + heading(i18n_->text("app.help.support"))
        + QStringLiteral("<p>%1<br>%2</p>").arg(i18n_->text("app.help.email").toHtmlEscaped(),
                                                link(QStringLiteral("mailto:") + email, email))
        + QStringLiteral("<p>%1</p>").arg(link(QString::fromLatin1(kIssueTracker), i18n_->text("app.help.feedback")))
        + paragraphs(i18n_->text("app.help.feedback_hint")));
}
}  // namespace bf
