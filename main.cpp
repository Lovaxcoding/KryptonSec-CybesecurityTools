
#include <QApplication>
#include <QMainWindow>
#include <QWidget>
#include <QFrame>
#include <QLabel>
#include <QPushButton>
#include <QVBoxLayout>
#include <QHBoxLayout>
#include <QGridLayout>
#include <QStackedWidget>
#include <QLineEdit>
#include <QList>
#include <QTextEdit>
#include <QSpinBox>
#include <QStringList>
#include <QSizePolicy>
#include <functional>
#include "foundations/base64/base64.hpp"

#include "foundations/caesar-cipher/caesar.hpp"
#include "foundations/hash-identifier/hash_identifier.hpp"

class MainWindow : public QMainWindow {
public:
    MainWindow(QWidget *parent = nullptr)
        : QMainWindow(parent) {

        setWindowTitle("KryptonSec | Security Toolkit");
        resize(1280, 820);
        setMinimumSize(1000, 650);

        applyTheme();
        setupInterface();
    }

private:
    QStackedWidget *pages;
    QList<QPushButton*> navButtons;

    // --------------------------------
    // THEME
    // --------------------------------

    void applyTheme() {
        setStyleSheet(R"(
            * {
                font-family: "JetBrains Mono";
            }

            QMainWindow, QWidget#central {
                background: #0D0D10;
                color: #E4E4E7;
            }

            QFrame#sidebar {
                background: #131317;
                border-right: 1px solid #292930;
            }

            QLabel#logo {
                color: #EF4444;
                font-size: 21px;
                font-weight: 900;
            }

            QLabel#logoSub {
                color: #777780;
                font-size: 9px;
                letter-spacing: 2px;
            }

            QLabel#section {
                color: #686872;
                font-size: 10px;
                font-weight: bold;
                padding-left: 10px;
            }

            QPushButton#nav {
                background: transparent;
                color: #92929D;
                border: none;
                border-radius: 7px;
                text-align: left;
                padding: 12px 14px;
                font-size: 12px;
            }

            QPushButton#nav:hover {
                background: #222228;
                color: #FFFFFF;
            }

            QPushButton#nav:checked {
                background: #32191D;
                color: #F87171;
                border-left: 3px solid #DC2626;
                font-weight: bold;
            }

            QFrame#topbar {
                background: #111115;
                border-bottom: 1px solid #292930;
            }

            QLabel#pageTitle {
                font-size: 23px;
                font-weight: bold;
                color: #FAFAFA;
            }

            QLabel#muted {
                color: #85858F;
                font-size: 11px;
            }

            QLabel#eyebrow {
                color: #F87171;
                font-size: 10px;
                font-weight: bold;
                letter-spacing: 2px;
            }

            QFrame#hero {
                background: #191419;
                border: 1px solid #512329;
                border-radius: 12px;
            }

            QLabel#heroTitle {
                font-size: 25px;
                font-weight: bold;
                color: #FFFFFF;
            }

            QLabel#heroDescription {
                color: #A1A1AA;
                font-size: 11px;
            }

            QFrame#card {
                background: #17171C;
                border: 1px solid #292930;
                border-radius: 10px;
            }

            QFrame#card:hover {
                border: 1px solid #8B3038;
                background: #1C1A20;
            }

            QLabel#cardTitle {
                color: #F4F4F5;
                font-size: 14px;
                font-weight: bold;
            }

            QLabel#cardDescription {
                color: #92929D;
                font-size: 10px;
            }

            QLabel#tag {
                color: #F87171;
                background: #32191D;
                border-radius: 4px;
                padding: 5px 8px;
                font-size: 9px;
            }

            QPushButton#primary {
                background: #DC2626;
                color: white;
                border: none;
                border-radius: 6px;
                padding: 10px 16px;
                font-size: 11px;
                font-weight: bold;
            }

            QPushButton#primary:hover {
                background: #EF4444;
            }

            QPushButton#secondary {
                background: #25252C;
                color: #D4D4D8;
                border: 1px solid #38383F;
                border-radius: 6px;
                padding: 9px 14px;
                font-size: 10px;
            }

            QLineEdit {
                background: #1B1B21;
                color: white;
                border: 1px solid #303038;
                border-radius: 6px;
                padding: 9px 12px;
                font-size: 10px;
            }

            QLineEdit:focus {
                border: 1px solid #DC2626;
            }
            QTextEdit {
    background: #15151A;
    color: #E4E4E7;
    border: 1px solid #303038;
    border-radius: 8px;
    padding: 12px;
    font-size: 11px;
    selection-background-color: #7F1D1D;
    selection-color: #FFFFFF;
}

QTextEdit:focus {
    border: 1px solid #DC2626;
    background: #19191F;
}

QTextEdit:disabled {
    color: #686872;
    background: #111115;
    border: 1px solid #25252C;
}
QSpinBox {
    background: #1B1B21;
    color: #FFFFFF;
    border: 1px solid #303038;
    border-radius: 6px;
    padding: 8px 10px;
    font-size: 11px;
}

QSpinBox:focus {
    border: 1px solid #DC2626;
}

QSpinBox::up-button,
QSpinBox::down-button {
    background: #25252C;
    border: none;
    width: 20px;
}

QSpinBox::up-button:hover,
QSpinBox::down-button:hover {
    background: #7F1D1D;
}

            QFrame#activity {
                background: #17171C;
                border: 1px solid #292930;
                border-radius: 10px;
            }
        )");
    }

    // --------------------------------
    // REUSABLE COMPONENTS
    // --------------------------------

    QPushButton *createNav(
        const QString &text,
        int index
    ) {
        auto *button = new QPushButton(text);

        button->setObjectName("nav");
        button->setCheckable(true);
        button->setMinimumHeight(40);

        connect(button, &QPushButton::clicked,
                this, [this, button, index]() {

            pages->setCurrentIndex(index);

            for (auto *nav : navButtons) {
                nav->setChecked(nav == button);
            }
        });

        navButtons.append(button);
        return button;
    }

    QFrame *createToolCard(
        const QString &name,
        const QString &description,
        const QString &category,
        const QString &status
    ) {
        auto *card = new QFrame;
        card->setObjectName("card");
        card->setMinimumHeight(175);

        auto *layout = new QVBoxLayout(card);
        layout->setContentsMargins(18, 17, 18, 17);
        layout->setSpacing(12);

        auto *top = new QHBoxLayout;

        auto *tag = new QLabel(category);
        tag->setObjectName("tag");

        auto *state = new QLabel(status);
        state->setObjectName("muted");

        top->addWidget(tag);
        top->addStretch();
        top->addWidget(state);

        auto *title = new QLabel(name);
        title->setObjectName("cardTitle");

        auto *details = new QLabel(description);
        details->setObjectName("cardDescription");
        details->setWordWrap(true);

        auto *bottom = new QHBoxLayout;

        auto *access = new QPushButton("Explore  →");
        access->setObjectName("secondary");

        bottom->addWidget(access);
        bottom->addStretch();

        layout->addLayout(top);
        layout->addWidget(title);
        layout->addWidget(details);
        layout->addStretch();
        layout->addLayout(bottom);

        return card;
    }

    // --------------------------------
    // DASHBOARD
    // --------------------------------

    QWidget *createDashboard() {
        auto *page = new QWidget;
        auto *layout = new QVBoxLayout(page);

        layout->setContentsMargins(32, 28, 32, 24);
        layout->setSpacing(22);

        // Welcome section

        auto *eyebrow = new QLabel("OVERVIEW / MAIN");
        eyebrow->setObjectName("eyebrow");

        auto *title = new QLabel("Dashboard");
        title->setObjectName("pageTitle");

        auto *subtitle = new QLabel(
            "Your personal cybersecurity development environment."
        );
        subtitle->setObjectName("muted");

        layout->addWidget(eyebrow);
        layout->addWidget(title);
        layout->addWidget(subtitle);

        // Hero

        auto *hero = new QFrame;
        hero->setObjectName("hero");
        hero->setMinimumHeight(175);

        auto *heroLayout = new QVBoxLayout(hero);
        heroLayout->setContentsMargins(25, 20, 25, 20);
        heroLayout->setSpacing(10);

        auto *heroLabel = new QLabel("KRYPTONSEC / TOOLKIT");
        heroLabel->setObjectName("eyebrow");

        auto *heroTitle = new QLabel(
            "Build. Understand. Secure."
        );
        heroTitle->setObjectName("heroTitle");

        auto *heroDescription = new QLabel(
            "A collection of cybersecurity tools built from scratch in C++."
        );
        heroDescription->setObjectName("heroDescription");

        auto *heroButton = new QPushButton("Explore Foundations  →");
        heroButton->setObjectName("primary");

        connect(heroButton, &QPushButton::clicked,
                this, [this]() {
            pages->setCurrentIndex(1);

            for (int i = 0; i < navButtons.size(); ++i)
                navButtons[i]->setChecked(i == 1);
        });

        heroLayout->addWidget(heroLabel);
        heroLayout->addWidget(heroTitle);
        heroLayout->addWidget(heroDescription);
        heroLayout->addSpacing(5);
        heroLayout->addWidget(heroButton, 0, Qt::AlignLeft);

        layout->addWidget(hero);

        // Section heading

        auto *section = new QHBoxLayout;

        auto *toolsTitle = new QLabel("Tool Categories");
        toolsTitle->setObjectName("pageTitle");

        auto *count = new QLabel("03 MODULES");
        count->setObjectName("eyebrow");

        section->addWidget(toolsTitle);
        section->addStretch();
        section->addWidget(count);

        layout->addLayout(section);

        // Cards

        auto *grid = new QGridLayout;
        grid->setSpacing(14);

        grid->addWidget(
            createToolCard(
                "Foundations",
                "Cryptography, encoding and fundamental algorithms.",
                "CORE",
                "01 AVAILABLE"
            ), 0, 0
        );

        grid->addWidget(
            createToolCard(
                "Networking",
                "Network communication and analysis utilities.",
                "NETWORK",
                "COMING SOON"
            ), 0, 1
        );

        grid->addWidget(
            createToolCard(
                "System",
                "System inspection and security utilities.",
                "SYSTEM",
                "COMING SOON"
            ), 1, 0
        );

        grid->addWidget(
            createToolCard(
                "Shared",
                "Reusable libraries and common components.",
                "LIBRARY",
                "IN DEVELOPMENT"
            ), 1, 1
        );

        layout->addLayout(grid);
        layout->addStretch();

        // Footer

        // auto *footer = new QLabel(
        //     "KRYPTONSEC-CPP  /  C++20  /  QT6  /  BUILD 01"
        // );
        // footer->setObjectName("muted");
        //
        // layout->addWidget(footer);

        return page;
    }

    // --------------------------------
    // MODULE PAGES
    // --------------------------------

QWidget *createCaesarPage() {
    auto *page = new QWidget;
    auto *layout = new QVBoxLayout(page);

    layout->setContentsMargins(32, 30, 32, 25);
    layout->setSpacing(18);

    // Header
    auto *backButton = new QPushButton("← Back to Foundations");
    backButton->setObjectName("secondary");

    connect(backButton, &QPushButton::clicked,
            this, [this]() {
        pages->setCurrentIndex(1);
        navButtons[1]->setChecked(true);
    });

    auto *title = new QLabel("Caesar Cipher");
    title->setObjectName("pageTitle");

    auto *description = new QLabel(
        "Classical substitution cipher / Encryption & Decryption"
    );
    description->setObjectName("muted");

    // Input
    auto *inputLabel = new QLabel("INPUT MESSAGE");

    auto *input = new QTextEdit;
    input->setPlaceholderText("Enter your message...");
    input->setMinimumHeight(70);

    // Key
    auto *keyLabel = new QLabel("ROTATION KEY");

    auto *key = new QSpinBox;
    key->setRange(0, 25);
    key->setValue(3);

    // Actions
    auto *actions = new QHBoxLayout;

    auto *encryptButton = new QPushButton("Encrypt");
    encryptButton->setObjectName("primary");

    auto *decryptButton = new QPushButton("Decrypt");
    decryptButton->setObjectName("secondary");

    auto *clearButton = new QPushButton("Clear");
    clearButton->setObjectName("secondary");

    actions->addWidget(encryptButton);
    actions->addWidget(decryptButton);
    actions->addWidget(clearButton);
    actions->addStretch();

    // Output
    auto *outputLabel = new QLabel("OUTPUT RESULT");

    auto *output = new QTextEdit;
    output->setReadOnly(true);
    output->setPlaceholderText("Your result will appear here...");
    output->setMinimumHeight(70);

    // Encryption
    connect(encryptButton, &QPushButton::clicked,
            this, [input, output, key]() {

        CaesarCipher cipher(key->value());

        const std::string result = cipher.encrypt(
            input->toPlainText().toStdString()
        );

        output->setPlainText(
            QString::fromStdString(result)
        );
    });

    // Decryption
    connect(decryptButton, &QPushButton::clicked,
            this, [input, output, key]() {

        CaesarCipher cipher(key->value());

        const std::string result = cipher.decrypt(
            input->toPlainText().toStdString()
        );

        output->setPlainText(
            QString::fromStdString(result)
        );
    });

    // Clear
    connect(clearButton, &QPushButton::clicked,
            this, [input, output]() {
        input->clear();
        output->clear();
    });

    layout->addWidget(backButton, 0, Qt::AlignLeft);
    layout->addWidget(title);
    layout->addWidget(description);

    layout->addSpacing(15);

    layout->addWidget(inputLabel);
    layout->addWidget(input);

    layout->addWidget(keyLabel);
    layout->addWidget(key);

    layout->addLayout(actions);

    layout->addWidget(outputLabel);
    layout->addWidget(output);

    layout->addStretch();

    return page;
}
    QWidget *createBase64Page() {
    auto *page = new QWidget;
    auto *layout = new QVBoxLayout(page);

    layout->setContentsMargins(32, 30, 32, 25);
    layout->setSpacing(18);

    // Back button
    auto *backButton = new QPushButton("← Back to Foundations");
    backButton->setObjectName("secondary");

    connect(backButton, &QPushButton::clicked,
            this, [this]() {
        pages->setCurrentIndex(1);
        navButtons[1]->setChecked(true);
    });

    // Header
    auto *title = new QLabel("Base64 Encoder / Decoder");
    title->setObjectName("pageTitle");

    auto *description = new QLabel(
        "Binary-to-text encoding / Encoding & Decoding"
    );
    description->setObjectName("muted");

    // Input
    auto *inputLabel = new QLabel("INPUT MESSAGE");

    auto *input = new QTextEdit;
    input->setPlaceholderText("Enter your text or Base64...");
    input->setMinimumHeight(100);

    // Actions
    auto *actions = new QHBoxLayout;

    auto *encodeButton = new QPushButton("Encode");
    encodeButton->setObjectName("primary");

    auto *decodeButton = new QPushButton("Decode");
    decodeButton->setObjectName("secondary");

    auto *clearButton = new QPushButton("Clear");
    clearButton->setObjectName("secondary");

    actions->addWidget(encodeButton);
    actions->addWidget(decodeButton);
    actions->addWidget(clearButton);
    actions->addStretch();

    // Output
    auto *outputLabel = new QLabel("OUTPUT RESULT");

    auto *output = new QTextEdit;
    output->setReadOnly(true);
    output->setPlaceholderText("Your result will appear here...");
    output->setMinimumHeight(100);

    // Encoding
    connect(encodeButton, &QPushButton::clicked,
            this, [input, output]() {

        const std::string result = encode(
            input->toPlainText().toStdString()
        );

        output->setPlainText(
            QString::fromStdString(result)
        );
    });

    // Decoding
    connect(decodeButton, &QPushButton::clicked,
            this, [input, output]() {

        const std::string result = decode(
            input->toPlainText().toStdString()
        );

        output->setPlainText(
            QString::fromStdString(result)
        );
    });

    // Clear
    connect(clearButton, &QPushButton::clicked,
            this, [input, output]() {
        input->clear();
        output->clear();
    });

    // Layout
    layout->addWidget(backButton, 0, Qt::AlignLeft);
    layout->addWidget(title);
    layout->addWidget(description);

    layout->addSpacing(15);

    layout->addWidget(inputLabel);
    layout->addWidget(input);

    layout->addLayout(actions);

    layout->addWidget(outputLabel);
    layout->addWidget(output);

    layout->addStretch();

    return page;
}
    QWidget *createHashIdentifierPage() {
    auto *page = new QWidget;
    auto *layout = new QVBoxLayout(page);

    layout->setContentsMargins(32, 30, 32, 25);
    layout->setSpacing(18);

    // Back button
    auto *backButton = new QPushButton("← Back to Foundations");
    backButton->setObjectName("secondary");

    connect(backButton, &QPushButton::clicked,
            this, [this]() {
        pages->setCurrentIndex(1);
        navButtons[1]->setChecked(true);
    });

    // Header
    auto *title = new QLabel("Hash Identifier");
    title->setObjectName("pageTitle");

    auto *description = new QLabel(
        "Cryptographic hash recognition / Pattern-based identification"
    );
    description->setObjectName("muted");

    // Input
    auto *inputLabel = new QLabel("INPUT HASH");

    auto *input = new QLineEdit;
    input->setPlaceholderText("Enter a hash...");

    // Actions
    auto *actions = new QHBoxLayout;

    auto *identifyButton = new QPushButton("Identify");
    identifyButton->setObjectName("primary");

    auto *clearButton = new QPushButton("Clear");
    clearButton->setObjectName("secondary");

    actions->addWidget(identifyButton);
    actions->addWidget(clearButton);
    actions->addStretch();

    // Output
    auto *outputLabel = new QLabel("IDENTIFICATION RESULTS");

    auto *output = new QTextEdit;
    output->setReadOnly(true);
    output->setPlaceholderText(
        "Detected algorithms will appear here..."
    );
    output->setMinimumHeight(180);

    // Identification
    connect(identifyButton, &QPushButton::clicked,
            this, [input, output]() {

        const std::string hash = input->text().toStdString();

        if (hash.empty()) {
            output->setPlainText("[-] Please enter a hash.");
            return;
        }

        const std::vector<HashResult> results = identifyHash(hash);

        if (results.empty()) {
            output->setPlainText("[-] No matching hash format found.");
            return;
        }

        QString resultText;

        for (const HashResult& result : results) {
            resultText += "Algorithm: "
                + QString::fromStdString(result.name) + "\n";

            resultText += "Description: "
                + QString::fromStdString(result.description) + "\n\n";
        }

        output->setPlainText(resultText);
    });

    // Clear
    connect(clearButton, &QPushButton::clicked,
            this, [input, output]() {
        input->clear();
        output->clear();
    });

    // Layout
    layout->addWidget(backButton, 0, Qt::AlignLeft);
    layout->addWidget(title);
    layout->addWidget(description);

    layout->addSpacing(15);

    layout->addWidget(inputLabel);
    layout->addWidget(input);

    layout->addLayout(actions);

    layout->addWidget(outputLabel);
    layout->addWidget(output);

    layout->addStretch();

    return page;
}

    QWidget *createModulePage(
    const QString &titleText,
    const QString &description,
    const QStringList &modules,
    std::function<void(int)> onModuleSelected = {}
) {
        auto *page = new QWidget;
        auto *layout = new QVBoxLayout(page);

        layout->setContentsMargins(32, 30, 32, 25);
        layout->setSpacing(18);

        auto *title = new QLabel(titleText);
        title->setObjectName("pageTitle");

        auto *subtitle = new QLabel(description);
        subtitle->setObjectName("muted");

        layout->addWidget(title);
        layout->addWidget(subtitle);

        auto *grid = new QGridLayout;
        grid->setSpacing(14);

        for (int i = 0; i < modules.size(); ++i) {
            // Create each tool card only once.
            auto *card = createToolCard(
                modules[i],
                "Cybersecurity development utility.",
                titleText.toUpper(),
                (titleText == "Foundations" && i <= 2)
                    ? "AVAILABLE"
                    : "PLANNED"
            );

            grid->addWidget(card, i / 2, i % 2);

            // Connect the Explore button of the first module.
            // Connect the Explore button of each module.
            if (onModuleSelected) {
                auto *button = card->findChild<QPushButton *>();

                if (button) {
                    connect(
                        button,
                        &QPushButton::clicked,
                        this,
                        [onModuleSelected, i]() {
                            onModuleSelected(i);
                        }
                    );
                }
            }
        }

        layout->addLayout(grid);
        layout->addStretch();

        return page;
    }

    // --------------------------------
    // MAIN INTERFACE
    // --------------------------------

    void setupInterface() {
        auto *central = new QWidget;
        central->setObjectName("central");

        auto *root = new QHBoxLayout(central);
        root->setContentsMargins(0, 0, 0, 0);
        root->setSpacing(0);

        // Sidebar

        auto *sidebar = new QFrame;
        sidebar->setObjectName("sidebar");
        sidebar->setFixedWidth(235);

        auto *sideLayout = new QVBoxLayout(sidebar);
        sideLayout->setContentsMargins(17, 25, 17, 20);
        sideLayout->setSpacing(8);

        auto *logo = new QLabel("KRYPTONSEC");
        logo->setObjectName("logo");

        auto *logoSub = new QLabel("SECURITY TOOLKIT");
        logoSub->setObjectName("logoSub");

        sideLayout->addWidget(logo);
        sideLayout->addWidget(logoSub);
        sideLayout->addSpacing(35);

        auto *workspace = new QLabel("WORKSPACE");
        workspace->setObjectName("section");

        sideLayout->addWidget(workspace);
        sideLayout->addWidget(createNav("⌂   Dashboard", 0));

        sideLayout->addSpacing(20);

        auto *categories = new QLabel("CATEGORIES");
        categories->setObjectName("section");

        sideLayout->addWidget(categories);

        sideLayout->addWidget(createNav("◈   Foundations", 1));
        sideLayout->addWidget(createNav("⌁   Networking", 2));
        sideLayout->addWidget(createNav("⚙   System", 3));

        sideLayout->addStretch();

        sideLayout->addWidget(createNav("⚙   Settings", 4));

        // Main area

        auto *mainArea = new QWidget;
        auto *mainLayout = new QVBoxLayout(mainArea);

        mainLayout->setContentsMargins(0, 0, 0, 0);
        mainLayout->setSpacing(0);

        // Topbar

        auto *topbar = new QFrame;
        topbar->setObjectName("topbar");
        topbar->setFixedHeight(65);

        auto *topLayout = new QHBoxLayout(topbar);
        topLayout->setContentsMargins(25, 10, 25, 10);

        auto *breadcrumb = new QLabel(
            "KRYPTONSEC  /  WORKSPACE"
        );
        breadcrumb->setObjectName("muted");

        auto *search = new QLineEdit;
        search->setPlaceholderText("Search tools...");
        search->setMaximumWidth(220);

        auto *status = new QLabel("●  SYSTEM STATUS : ONLINE");
        status->setStyleSheet(
            "color: #4ADE80; font-size: 10px; font-weight: bold;"
        );

        topLayout->addWidget(breadcrumb);
        topLayout->addStretch();
        topLayout->addWidget(search);
        topLayout->addSpacing(15);
        topLayout->addWidget(status);

        // Pages

        pages = new QStackedWidget;

        pages->addWidget(createDashboard());


        pages->addWidget(createModulePage(
    "Foundations",
    "Cryptographic and fundamental security algorithms.",
    {"Caesar Cipher", "Base64 Encoder", "Hashing"},
    [this](int moduleIndex) {

            switch (moduleIndex) {
                case 0:
                    pages->setCurrentIndex(5);
                    break;

                case 1:
                    pages->setCurrentIndex(6);
                    break;
                case 2:
                    pages->setCurrentIndex(7);
                    break;
                default:
                    break;
                }
            }
        ));


        pages->addWidget(createModulePage(
            "Networking",
            "Network communication and analysis.",
            {"Port Scanner", "TCP Client", "TCP Server"}
        ));

        pages->addWidget(createModulePage(
            "System",
            "System inspection and security utilities.",
            {"Process Manager", "File Analyzer"}
        ));

        pages->addWidget(createModulePage(
            "Settings",
            "Configure your application.",
            {"Appearance", "About KryptonSec"}
        ));

        // Index 5: Caesar Cipher tool page.
        pages->addWidget(createCaesarPage());
        // Index 6: Base64 Encoder / Decoder
        pages->addWidget(createBase64Page());
        // Index 7: Hash Identifier
        pages->addWidget(createHashIdentifierPage());
        mainLayout->addWidget(topbar);
        mainLayout->addWidget(pages, 1);

        root->addWidget(sidebar);
        root->addWidget(mainArea, 1);

        setCentralWidget(central);

        navButtons[0]->setChecked(true);
    }
};

int main(int argc, char *argv[]) {
    QApplication app(argc, argv);

    app.setApplicationName("KryptonSec");
    app.setOrganizationName("KryptonSec");

    MainWindow window;
    window.show();

    return app.exec();
}
