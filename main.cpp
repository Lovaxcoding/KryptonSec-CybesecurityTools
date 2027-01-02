#include <QApplication>
#include <QMainWindow>
#include <QWidget>
#include <QFrame>
#include <QLabel>
#include <QPushButton>
#include <QVBoxLayout>
#include <QUrlQuery>
#include <QHBoxLayout>
#include <QGridLayout>
#include <QStackedWidget>
#include <QLineEdit>
#include <QList>
#include <QTextEdit>
#include <QSpinBox>
#include <QFileDialog>
#include <QStringList>
#include <QSizePolicy>
#include <QScrollArea>
#include <QNetworkAccessManager>
#include <QNetworkReply>
#include <QNetworkRequest>
#include <QJsonDocument>
#include <QJsonObject>
#include <QJsonArray>
#include <QUrl>
#include <QTimer>
#include <functional>

#include "foundations/base64/base64.hpp"
#include "foundations/caesar-cipher/caesar.hpp"
#include "foundations/hash-identifier/hash_identifier.hpp"
#include "foundations/file-identifier/file_reader.hpp"
#include "foundations/file-identifier/file_identifier.hpp"

class MainWindow : public QMainWindow {
public:
    MainWindow(QWidget *parent = nullptr)
        : QMainWindow(parent) {

        setWindowTitle("KryptonSec // Security Arsenal");
        resize(1360, 900);
        setMinimumSize(1120, 720);

        networkManager = new QNetworkAccessManager(this);

        applyTheme();
        setupInterface();
    }

private:
    QStackedWidget *pages;
    QList<QPushButton*> navButtons;
    QNetworkAccessManager *networkManager;

    // Labels mis à jour dynamiquement
    QLabel *weatherTempLabel = nullptr;
    QLabel *weatherDescLabel = nullptr;
    QLabel *weatherWindLabel = nullptr;
    QVBoxLayout *newsLayout = nullptr;

    // --------------------------------
    // THEME — CRIMSON DARK RED HACKER
    // --------------------------------

void applyTheme() {
    setStyleSheet(R"(
        /* ==============================
           GLOBAL
        ============================== */

        * {
            font-family: "JetBrains Mono", "Cascadia Code", "Fira Code", monospace;
        }

        QMainWindow,
        QWidget#central,
        QWidget#mainArea,
        QStackedWidget {
            background-color: #000000;
            color: #E2E8F0;
            border: none;
        }

        QScrollArea,
        QScrollArea QWidget#qt_scrollarea_viewport {
            background-color: #000000;
            border: none;
        }

        /* ==============================
           SCROLLBAR
        ============================== */

        QScrollBar:vertical {
            background: #050505;
            width: 8px;
            margin: 0;
            border: none;
        }

        QScrollBar::handle:vertical {
            background: #3F0A18;
            border-radius: 4px;
            min-height: 30px;
        }

        QScrollBar::handle:vertical:hover {
            background: #BE123C;
        }

        QScrollBar::add-line:vertical,
        QScrollBar::sub-line:vertical {
            height: 0;
        }

        /* ==============================
           SIDEBAR
        ============================== */

        QFrame#sidebar {
            background: #050505;
            border-right: 1px solid #1A1A1F;
        }

        QLabel#logo {
            color: #F43F5E;
            font-size: 22px;
            font-weight: 900;
            letter-spacing: 1px;
        }

        QLabel#logoSub {
            color: #64748B;
            font-size: 9px;
            letter-spacing: 3px;
            font-weight: 600;
        }

        QLabel#section {
            color: #475569;
            font-size: 9px;
            font-weight: 700;
            letter-spacing: 1.5px;
            padding-left: 12px;
            padding-top: 6px;
        }

        /* ==============================
           NAVIGATION
        ============================== */

        QPushButton#nav {
            background: transparent;
            color: #94A3B8;
            border: none;
            border-radius: 6px;
            text-align: left;
            padding: 11px 14px;
            font-size: 12px;
            font-weight: 500;
        }

        QPushButton#nav:hover {
            background: #1A0A0E;
            color: #FDA4AF;
        }

        QPushButton#nav:checked {
            background: #2A0A12;
            color: #FB7185;
            border-left: 3px solid #E11D48;
            font-weight: 700;
        }

        /* ==============================
           PRIMARY BUTTON
        ============================== */

        QPushButton#primary {
            background: #BE123C;
            color: #FFFFFF;
            border: 1px solid #BE123C;
            border-radius: 5px;
            padding: 10px 18px;
            font-size: 11px;
            font-weight: 700;
            letter-spacing: 0.3px;
        }

        QPushButton#primary:hover {
            background: #E11D48;
            border-color: #E11D48;
        }

        QPushButton#primary:pressed {
            background: #9F1239;
            border-color: #9F1239;
        }

        QPushButton#primary:disabled {
            background: #3F0A18;
            color: #64748B;
            border-color: #3F0A18;
        }

        /* ==============================
           SECONDARY BUTTON
        ============================== */

        QPushButton#secondary {
            background: #111113;
            color: #CBD5E1;
            border: 1px solid #2A2A32;
            border-radius: 5px;
            padding: 9px 15px;
            font-size: 11px;
            font-weight: 600;
        }

        QPushButton#secondary:hover {
            background: #1C1C20;
            border-color: #BE123C;
            color: #FDA4AF;
        }

        QPushButton#secondary:pressed {
            background: #2A0A12;
        }

        QPushButton#secondary:disabled {
            background: #080808;
            color: #475569;
            border-color: #16161A;
        }

        /* ==============================
           TOPBAR
        ============================== */

        QFrame#topbar {
            background: #050505;
            border-bottom: 1px solid #1A1A1F;
        }

        QLabel#pageTitle {
            font-size: 24px;
            font-weight: 800;
            color: #F8FAFC;
            letter-spacing: -0.5px;
        }

        QLabel#muted {
            color: #64748B;
            font-size: 11px;
        }

        QLabel#eyebrow {
            color: #FB7185;
            font-size: 10px;
            font-weight: 700;
            letter-spacing: 2.5px;
        }

        /* ==============================
           HERO
        ============================== */

        QFrame#hero {
            background: qlineargradient(
                x1:0, y1:0, x2:1, y2:1,
                stop:0 #1A0A0E,
                stop:1 #0F0A0C
            );
            border: 1px solid #3F0A18;
            border-radius: 10px;
        }

        QLabel#heroTitle {
            font-size: 28px;
            font-weight: 900;
            color: #FFFFFF;
            letter-spacing: -0.8px;
        }

        QLabel#heroDescription {
            color: #94A3B8;
            font-size: 12px;
        }

        /* ==============================
           CARDS
        ============================== */

        QFrame#card {
            background: #0A0A0A;
            border: 1px solid #1A1A1F;
            border-left: 3px solid #3F0A18;
            border-radius: 8px;
        }

        QFrame#card:hover {
            border: 1px solid #9F1239;
            border-left: 3px solid #E11D48;
            background: #120A0E;
        }

        QLabel#cardTitle {
            color: #F1F5F9;
            font-size: 14px;
            font-weight: 700;
        }

        QLabel#cardDescription {
            color: #64748B;
            font-size: 11px;
        }

        QLabel#tag {
            color: #FDA4AF;
            background: #2A0A12;
            border: 1px solid #4C0519;
            border-radius: 4px;
            padding: 4px 8px;
            font-size: 9px;
            font-weight: 700;
            letter-spacing: 0.5px;
        }

        /* ==============================
           INPUTS
        ============================== */

        QLineEdit {
            background: #080808;
            color: #E2E8F0;
            border: 1px solid #1E1E24;
            border-radius: 5px;
            padding: 9px 12px;
            font-size: 11px;
            selection-background-color: #9F1239;
        }

        QLineEdit:focus {
            border: 1px solid #BE123C;
            background: #100A0C;
        }

        QTextEdit {
            background: #080808;
            color: #E2E8F0;
            border: 1px solid #1E1E24;
            border-radius: 6px;
            padding: 12px;
            font-size: 11px;
            selection-background-color: #9F1239;
            selection-color: #FFFFFF;
        }

        QTextEdit:focus {
            border: 1px solid #BE123C;
            background: #0E0A0C;
        }

        QSpinBox {
            background: #080808;
            color: #FFFFFF;
            border: 1px solid #1E1E24;
            border-radius: 5px;
            padding: 8px 10px;
            font-size: 11px;
        }

        QSpinBox:focus {
            border: 1px solid #BE123C;
        }

        QSpinBox::up-button,
        QSpinBox::down-button {
            background: #16161A;
            border: none;
            width: 22px;
        }

        QSpinBox::up-button:hover,
        QSpinBox::down-button:hover {
            background: #9F1239;
        }

        /* ==============================
           INTEL CARDS
        ============================== */

        QFrame#intelCard {
            background: #0A0A0A;
            border: 1px solid #1A1A1F;
            border-radius: 8px;
        }

        QLabel#intelTitle {
            color: #F1F5F9;
            font-size: 13px;
            font-weight: 700;
        }

        QLabel#intelMeta {
            color: #64748B;
            font-size: 10px;
        }
    )");
}


    // --------------------------------
    // HELPERS
    // --------------------------------
    QWidget *makeScrollable(QWidget *content) {
        auto *scroll = new QScrollArea;

        scroll->setWidget(content);
        scroll->setWidgetResizable(true);
        scroll->setHorizontalScrollBarPolicy(Qt::ScrollBarAlwaysOff);
        scroll->setVerticalScrollBarPolicy(Qt::ScrollBarAsNeeded);
        scroll->setFrameShape(QFrame::NoFrame);

        scroll->viewport()->setStyleSheet(
            "background-color: #000000;"
        );

        return scroll;
    }

    QPushButton *createNav(const QString &text, int index) {
        auto *button = new QPushButton(text);
        button->setObjectName("nav");
        button->setCheckable(true);
        button->setMinimumHeight(42);

        connect(button, &QPushButton::clicked, this, [this, button, index]() {
            pages->setCurrentIndex(index);
            for (auto *nav : navButtons)
                nav->setChecked(nav == button);
        });

        navButtons.append(button);
        return button;
    }

    QFrame *createToolCard(const QString &name, const QString &description,
                           const QString &category, const QString &status) {
        auto *card = new QFrame;
        card->setObjectName("card");
        card->setMinimumHeight(160);
        card->setCursor(Qt::PointingHandCursor);

        auto *layout = new QVBoxLayout(card);
        layout->setContentsMargins(18, 16, 18, 16);
        layout->setSpacing(10);

        auto *top = new QHBoxLayout;
        auto *tag = new QLabel(category);
        tag->setObjectName("tag");

        auto *state = new QLabel(status);
        state->setObjectName("muted");
        state->setStyleSheet("font-size: 10px; font-weight: 600;");

        top->addWidget(tag);
        top->addStretch();
        top->addWidget(state);

        auto *title = new QLabel(name);
        title->setObjectName("cardTitle");

        auto *details = new QLabel(description);
        details->setObjectName("cardDescription");
        details->setWordWrap(true);

        auto *bottom = new QHBoxLayout;
        auto *access = new QPushButton("ACCESS →");
        access->setObjectName("secondary");
        access->setFixedWidth(110);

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
    // API — WEATHER (Open-Meteo)
    // --------------------------------
    void fetchWeather() {
        // Antananarivo, Madagascar
        QUrl url("https://api.open-meteo.com/v1/forecast");
        QUrlQuery query;
        query.addQueryItem("latitude", "-18.8792");
        query.addQueryItem("longitude", "47.5079");
        query.addQueryItem("current", "temperature_2m,weather_code,wind_speed_10m,relative_humidity_2m");
        query.addQueryItem("timezone", "auto");
        url.setQuery(query);

        QNetworkRequest request(url);
        request.setHeader(QNetworkRequest::UserAgentHeader, "KryptonSec/1.0");

        auto *reply = networkManager->get(request);
        connect(reply, &QNetworkReply::finished, this, [this, reply]() {
            reply->deleteLater();
            if (reply->error() != QNetworkReply::NoError) {
                if (weatherTempLabel) weatherTempLabel->setText("--°C");
                if (weatherDescLabel) weatherDescLabel->setText("Unavailable");
                return;
            }

            const auto doc = QJsonDocument::fromJson(reply->readAll());
            const auto current = doc.object()["current"].toObject();

            const double temp = current["temperature_2m"].toDouble();
            const int code = current["weather_code"].toInt();
            const double wind = current["wind_speed_10m"].toDouble();
            const int humidity = current["relative_humidity_2m"].toInt();

            QString desc;
            if (code == 0) desc = "Clear sky";
            else if (code <= 3) desc = "Partly cloudy";
            else if (code <= 48) desc = "Foggy";
            else if (code <= 67) desc = "Rain";
            else if (code <= 77) desc = "Snow";
            else if (code <= 82) desc = "Rain showers";
            else desc = "Storm";

            if (weatherTempLabel)
                weatherTempLabel->setText(QString("%1°C").arg(temp, 0, 'f', 1));
            if (weatherDescLabel)
                weatherDescLabel->setText(desc);
            if (weatherWindLabel)
                weatherWindLabel->setText(QString("Wind %1 km/h  •  Humidity %2%")
                                             .arg(wind, 0, 'f', 0).arg(humidity));
        });
    }

    // --------------------------------
    // API — CYBER NEWS (HN Algolia)
    // --------------------------------
    void fetchCyberNews() {
        QUrl url("https://hn.algolia.com/api/v1/search");
        QUrlQuery query;
        query.addQueryItem("query", "cybersecurity");
        query.addQueryItem("tags", "story");
        query.addQueryItem("hitsPerPage", "6");
        url.setQuery(query);

        QNetworkRequest request(url);
        request.setHeader(QNetworkRequest::UserAgentHeader, "KryptonSec/1.0");

        auto *reply = networkManager->get(request);
        connect(reply, &QNetworkReply::finished, this, [this, reply]() {
            reply->deleteLater();

            // Clear previous
            if (newsLayout) {
                QLayoutItem *item;
                while ((item = newsLayout->takeAt(0)) != nullptr) {
                    if (item->widget()) item->widget()->deleteLater();
                    delete item;
                }
            }

            if (reply->error() != QNetworkReply::NoError) {
                auto *fallback = new QLabel("Unable to reach intel feed.");
                fallback->setObjectName("muted");
                if (newsLayout) newsLayout->addWidget(fallback);
                return;
            }

            const auto doc = QJsonDocument::fromJson(reply->readAll());
            const auto hits = doc.object()["hits"].toArray();

            int count = 0;
            for (const auto &hit : hits) {
                if (count >= 5) break;
                const auto obj = hit.toObject();
                const QString title = obj["title"].toString();
                const QString author = obj["author"].toString();
                const int points = obj["points"].toInt();

                if (title.isEmpty()) continue;

                auto *item = new QFrame;
                item->setObjectName("intelCard");
                auto *il = new QVBoxLayout(item);
                il->setContentsMargins(12, 10, 12, 10);
                il->setSpacing(4);

                auto *t = new QLabel(title);
                t->setObjectName("intelTitle");
                t->setWordWrap(true);

                auto *m = new QLabel(QString("by %1  •  %2 pts").arg(author).arg(points));
                m->setObjectName("intelMeta");

                il->addWidget(t);
                il->addWidget(m);

                if (newsLayout) newsLayout->addWidget(item);
                ++count;
            }

            if (count == 0 && newsLayout) {
                auto *empty = new QLabel("No recent intel.");
                empty->setObjectName("muted");
                newsLayout->addWidget(empty);
            }
        });
    }

    // --------------------------------
    // DASHBOARD
    // --------------------------------
    QWidget *createDashboard() {
        auto *content = new QWidget;
        auto *layout = new QVBoxLayout(content);
        layout->setContentsMargins(36, 28, 36, 36);
        layout->setSpacing(22);

        // Header
        auto *eyebrow = new QLabel("OVERVIEW // COMMAND");
        eyebrow->setObjectName("eyebrow");

        auto *title = new QLabel("Command Center");
        title->setObjectName("pageTitle");

        auto *subtitle = new QLabel("Operational cybersecurity toolkit — offline core, live intel.");
        subtitle->setObjectName("muted");

        layout->addWidget(eyebrow);
        layout->addWidget(title);
        layout->addWidget(subtitle);

        // Hero
        auto *hero = new QFrame;
        hero->setObjectName("hero");
        hero->setMinimumHeight(150);

        auto *heroLayout = new QVBoxLayout(hero);
        heroLayout->setContentsMargins(26, 20, 26, 20);
        heroLayout->setSpacing(8);

        auto *heroLabel = new QLabel("KRYPTONSEC // ARSENAL");
        heroLabel->setObjectName("eyebrow");

        auto *heroTitle = new QLabel("Build. Break. Secure.");
        heroTitle->setObjectName("heroTitle");

        auto *heroDescription = new QLabel(
            "Low-level security tools written from scratch in modern C++. No black-box dependencies."
        );
        heroDescription->setObjectName("heroDescription");

        auto *heroButton = new QPushButton("ENTER FOUNDATIONS →");
        heroButton->setObjectName("primary");
        heroButton->setFixedWidth(210);

        connect(heroButton, &QPushButton::clicked, this, [this]() {
            pages->setCurrentIndex(1);
            for (int i = 0; i < navButtons.size(); ++i)
                navButtons[i]->setChecked(i == 1);
        });

        heroLayout->addWidget(heroLabel);
        heroLayout->addWidget(heroTitle);
        heroLayout->addWidget(heroDescription);
        heroLayout->addSpacing(4);
        heroLayout->addWidget(heroButton, 0, Qt::AlignLeft);

        layout->addWidget(hero);

        // Modules section
        auto *section = new QHBoxLayout;
        auto *toolsTitle = new QLabel("Modules");
        toolsTitle->setObjectName("pageTitle");
        toolsTitle->setStyleSheet("font-size: 18px;");

        auto *count = new QLabel("04 UNITS");
        count->setObjectName("eyebrow");

        section->addWidget(toolsTitle);
        section->addStretch();
        section->addWidget(count);
        layout->addLayout(section);

        auto *grid = new QGridLayout;
        grid->setSpacing(14);

        grid->addWidget(createToolCard(
            "Foundations",
            "Cryptography, encoding, hashing and file signature analysis.",
            "CORE", "ONLINE"), 0, 0);

        grid->addWidget(createToolCard(
            "Networking",
            "Raw sockets, scanners and protocol utilities.",
            "NET", "LOCKED"), 0, 1);

        grid->addWidget(createToolCard(
            "System",
            "Process inspection, memory and filesystem tools.",
            "SYS", "LOCKED"), 1, 0);

        grid->addWidget(createToolCard(
            "Shared Core",
            "Common primitives and reusable security components.",
            "LIB", "DEV"), 1, 1);

        layout->addLayout(grid);

        // ========== LIVE INTEL + WEATHER ==========
        auto *intelHeader = new QHBoxLayout;
        auto *intelTitle = new QLabel("Live Intel");
        intelTitle->setObjectName("pageTitle");
        intelTitle->setStyleSheet("font-size: 18px;");

        auto *refreshBtn = new QPushButton("REFRESH");
        refreshBtn->setObjectName("secondary");
        refreshBtn->setFixedWidth(100);
        connect(refreshBtn, &QPushButton::clicked, this, [this]() {
            fetchWeather();
            fetchCyberNews();
        });

        intelHeader->addWidget(intelTitle);
        intelHeader->addStretch();
        intelHeader->addWidget(refreshBtn);
        layout->addLayout(intelHeader);

        auto *intelRow = new QHBoxLayout;
        intelRow->setSpacing(16);

        // --- Weather Card ---
        auto *weatherCard = new QFrame;
        weatherCard->setObjectName("card");
        weatherCard->setMinimumWidth(260);
        weatherCard->setMaximumWidth(300);

        auto *wLayout = new QVBoxLayout(weatherCard);
        wLayout->setContentsMargins(18, 16, 18, 16);
        wLayout->setSpacing(8);

        auto *wTag = new QLabel("LOCAL");
        wTag->setObjectName("tag");

        auto *wLoc = new QLabel("Antananarivo, MG");
        wLoc->setObjectName("muted");
        wLoc->setStyleSheet("font-size: 11px;");

        weatherTempLabel = new QLabel("--°C");
        weatherTempLabel->setStyleSheet("font-size: 32px; font-weight: 800; color: #F8FAFC;");

        weatherDescLabel = new QLabel("Loading...");
        weatherDescLabel->setObjectName("cardTitle");

        weatherWindLabel = new QLabel("");
        weatherWindLabel->setObjectName("muted");

        wLayout->addWidget(wTag, 0, Qt::AlignLeft);
        wLayout->addWidget(wLoc);
        wLayout->addSpacing(6);
        wLayout->addWidget(weatherTempLabel);
        wLayout->addWidget(weatherDescLabel);
        wLayout->addWidget(weatherWindLabel);
        wLayout->addStretch();

        // --- News Card ---
        auto *newsCard = new QFrame;
        newsCard->setObjectName("card");

        auto *nLayout = new QVBoxLayout(newsCard);
        nLayout->setContentsMargins(18, 16, 18, 16);
        nLayout->setSpacing(10);

        auto *nHeader = new QHBoxLayout;
        auto *nTag = new QLabel("THREAT FEED");
        nTag->setObjectName("tag");
        auto *nSrc = new QLabel("Hacker News • filtered");
        nSrc->setObjectName("muted");
        nSrc->setStyleSheet("font-size: 10px;");

        nHeader->addWidget(nTag);
        nHeader->addStretch();
        nHeader->addWidget(nSrc);

        nLayout->addLayout(nHeader);

        newsLayout = new QVBoxLayout;
        newsLayout->setSpacing(8);
        nLayout->addLayout(newsLayout);
        nLayout->addStretch();

        intelRow->addWidget(weatherCard);
        intelRow->addWidget(newsCard, 1);

        layout->addLayout(intelRow);
        layout->addStretch();

        // Trigger first fetch
        QTimer::singleShot(300, this, [this]() {
            fetchWeather();
            fetchCyberNews();
        });

        return makeScrollable(content);
    }

    // --------------------------------
    // TOOL PAGES (scrollable)
    // --------------------------------
    QWidget *createCaesarPage() {
        auto *content = new QWidget;
        auto *layout = new QVBoxLayout(content);
        layout->setContentsMargins(36, 30, 36, 36);
        layout->setSpacing(16);

        auto *backButton = new QPushButton("← BACK TO FOUNDATIONS");
        backButton->setObjectName("secondary");
        connect(backButton, &QPushButton::clicked, this, [this]() {
            pages->setCurrentIndex(1);
            navButtons[1]->setChecked(true);
        });

        auto *title = new QLabel("Caesar Cipher");
        title->setObjectName("pageTitle");

        auto *description = new QLabel("Classical substitution cipher — Encryption & Decryption");
        description->setObjectName("muted");

        auto *inputLabel = new QLabel("INPUT MESSAGE");
        inputLabel->setObjectName("eyebrow");

        auto *input = new QTextEdit;
        input->setPlaceholderText("Enter plaintext or ciphertext...");
        input->setMinimumHeight(90);

        auto *keyLabel = new QLabel("ROTATION KEY (0-25)");
        keyLabel->setObjectName("eyebrow");

        auto *key = new QSpinBox;
        key->setRange(0, 25);
        key->setValue(3);
        key->setFixedWidth(120);

        auto *actions = new QHBoxLayout;
        auto *encryptButton = new QPushButton("ENCRYPT");
        encryptButton->setObjectName("primary");
        auto *decryptButton = new QPushButton("DECRYPT");
        decryptButton->setObjectName("secondary");
        auto *clearButton = new QPushButton("CLEAR");
        clearButton->setObjectName("secondary");

        actions->addWidget(encryptButton);
        actions->addWidget(decryptButton);
        actions->addWidget(clearButton);
        actions->addStretch();

        auto *outputLabel = new QLabel("OUTPUT");
        outputLabel->setObjectName("eyebrow");

        auto *output = new QTextEdit;
        output->setReadOnly(true);
        output->setPlaceholderText("Result will appear here...");
        output->setMinimumHeight(90);

        connect(encryptButton, &QPushButton::clicked, this, [input, output, key]() {
            CaesarCipher cipher(key->value());
            output->setPlainText(QString::fromStdString(
                cipher.encrypt(input->toPlainText().toStdString())));
        });

        connect(decryptButton, &QPushButton::clicked, this, [input, output, key]() {
            CaesarCipher cipher(key->value());
            output->setPlainText(QString::fromStdString(
                cipher.decrypt(input->toPlainText().toStdString())));
        });

        connect(clearButton, &QPushButton::clicked, this, [input, output]() {
            input->clear();
            output->clear();
        });

        layout->addWidget(backButton, 0, Qt::AlignLeft);
        layout->addWidget(title);
        layout->addWidget(description);
        layout->addSpacing(10);
        layout->addWidget(inputLabel);
        layout->addWidget(input);
        layout->addWidget(keyLabel);
        layout->addWidget(key);
        layout->addLayout(actions);
        layout->addWidget(outputLabel);
        layout->addWidget(output);
        layout->addStretch();

        return makeScrollable(content);
    }

    QWidget *createBase64Page() {
        auto *content = new QWidget;
        auto *layout = new QVBoxLayout(content);
        layout->setContentsMargins(36, 30, 36, 36);
        layout->setSpacing(16);

        auto *backButton = new QPushButton("← BACK TO FOUNDATIONS");
        backButton->setObjectName("secondary");
        connect(backButton, &QPushButton::clicked, this, [this]() {
            pages->setCurrentIndex(1);
            navButtons[1]->setChecked(true);
        });

        auto *title = new QLabel("Base64 Encoder / Decoder");
        title->setObjectName("pageTitle");

        auto *description = new QLabel("Binary-to-text encoding — Encode & Decode");
        description->setObjectName("muted");

        auto *inputLabel = new QLabel("INPUT");
        inputLabel->setObjectName("eyebrow");

        auto *input = new QTextEdit;
        input->setPlaceholderText("Enter text or Base64 string...");
        input->setMinimumHeight(120);

        auto *actions = new QHBoxLayout;
        auto *encodeButton = new QPushButton("ENCODE");
        encodeButton->setObjectName("primary");
        auto *decodeButton = new QPushButton("DECODE");
        decodeButton->setObjectName("secondary");
        auto *clearButton = new QPushButton("CLEAR");
        clearButton->setObjectName("secondary");

        actions->addWidget(encodeButton);
        actions->addWidget(decodeButton);
        actions->addWidget(clearButton);
        actions->addStretch();

        auto *outputLabel = new QLabel("OUTPUT");
        outputLabel->setObjectName("eyebrow");

        auto *output = new QTextEdit;
        output->setReadOnly(true);
        output->setPlaceholderText("Result will appear here...");
        output->setMinimumHeight(120);

        connect(encodeButton, &QPushButton::clicked, this, [input, output]() {
            output->setPlainText(QString::fromStdString(
                encode(input->toPlainText().toStdString())));
        });

        connect(decodeButton, &QPushButton::clicked, this, [input, output]() {
            output->setPlainText(QString::fromStdString(
                decode(input->toPlainText().toStdString())));
        });

        connect(clearButton, &QPushButton::clicked, this, [input, output]() {
            input->clear();
            output->clear();
        });

        layout->addWidget(backButton, 0, Qt::AlignLeft);
        layout->addWidget(title);
        layout->addWidget(description);
        layout->addSpacing(10);
        layout->addWidget(inputLabel);
        layout->addWidget(input);
        layout->addLayout(actions);
        layout->addWidget(outputLabel);
        layout->addWidget(output);
        layout->addStretch();

        return makeScrollable(content);
    }

    QWidget *createHashIdentifierPage() {
        auto *content = new QWidget;
        auto *layout = new QVBoxLayout(content);
        layout->setContentsMargins(36, 30, 36, 36);
        layout->setSpacing(16);

        auto *backButton = new QPushButton("← BACK TO FOUNDATIONS");
        backButton->setObjectName("secondary");
        connect(backButton, &QPushButton::clicked, this, [this]() {
            pages->setCurrentIndex(1);
            navButtons[1]->setChecked(true);
        });

        auto *title = new QLabel("Hash Identifier");
        title->setObjectName("pageTitle");

        auto *description = new QLabel("Cryptographic hash recognition — Pattern matching");
        description->setObjectName("muted");

        auto *inputLabel = new QLabel("HASH STRING");
        inputLabel->setObjectName("eyebrow");

        auto *input = new QLineEdit;
        input->setPlaceholderText("Paste hash here...");

        auto *actions = new QHBoxLayout;
        auto *identifyButton = new QPushButton("IDENTIFY");
        identifyButton->setObjectName("primary");
        auto *clearButton = new QPushButton("CLEAR");
        clearButton->setObjectName("secondary");

        actions->addWidget(identifyButton);
        actions->addWidget(clearButton);
        actions->addStretch();

        auto *outputLabel = new QLabel("RESULTS");
        outputLabel->setObjectName("eyebrow");

        auto *output = new QTextEdit;
        output->setReadOnly(true);
        output->setPlaceholderText("Detected algorithms will appear here...");
        output->setMinimumHeight(220);

        connect(identifyButton, &QPushButton::clicked, this, [input, output]() {
            const std::string hash = input->text().toStdString();
            if (hash.empty()) {
                output->setPlainText("[-] No hash provided.");
                return;
            }

            const auto results = identifyHash(hash);
            if (results.empty()) {
                output->setPlainText("[-] No matching signature found.");
                return;
            }

            QString resultText;
            for (const auto& result : results) {
                resultText += "▸ " + QString::fromStdString(result.name) + "\n";
                resultText += "  " + QString::fromStdString(result.description) + "\n\n";
            }
            output->setPlainText(resultText);
        });

        connect(clearButton, &QPushButton::clicked, this, [input, output]() {
            input->clear();
            output->clear();
        });

        layout->addWidget(backButton, 0, Qt::AlignLeft);
        layout->addWidget(title);
        layout->addWidget(description);
        layout->addSpacing(10);
        layout->addWidget(inputLabel);
        layout->addWidget(input);
        layout->addLayout(actions);
        layout->addWidget(outputLabel);
        layout->addWidget(output);
        layout->addStretch();

        return makeScrollable(content);
    }

    QWidget *createFileIdentifierPage() {
        auto *content = new QWidget;
        auto *layout = new QVBoxLayout(content);
        layout->setContentsMargins(36, 30, 36, 36);
        layout->setSpacing(16);

        auto *backButton = new QPushButton("← BACK TO FOUNDATIONS");
        backButton->setObjectName("secondary");
        connect(backButton, &QPushButton::clicked, this, [this]() {
            pages->setCurrentIndex(1);
            navButtons[1]->setChecked(true);
        });

        auto *title = new QLabel("File Identifier");
        title->setObjectName("pageTitle");

        auto *description = new QLabel("Magic byte / file signature analysis");
        description->setObjectName("muted");

        auto *fileLabel = new QLabel("TARGET FILE");
        fileLabel->setObjectName("eyebrow");

        auto *filePath = new QLineEdit;
        filePath->setReadOnly(true);
        filePath->setPlaceholderText("No file selected...");

        auto *browseButton = new QPushButton("BROWSE FILE");
        browseButton->setObjectName("primary");
        browseButton->setFixedWidth(140);

        auto *actions = new QHBoxLayout;
        auto *identifyButton = new QPushButton("ANALYZE");
        identifyButton->setObjectName("primary");
        auto *clearButton = new QPushButton("CLEAR");
        clearButton->setObjectName("secondary");

        actions->addWidget(identifyButton);
        actions->addWidget(clearButton);
        actions->addStretch();

        auto *outputLabel = new QLabel("SIGNATURE MATCHES");
        outputLabel->setObjectName("eyebrow");

        auto *output = new QTextEdit;
        output->setReadOnly(true);
        output->setPlaceholderText("Detected formats will appear here...");
        output->setMinimumHeight(240);

        connect(browseButton, &QPushButton::clicked, this, [this, filePath, output]() {
            const QString path = QFileDialog::getOpenFileName(
                this, "Select target file", QString(), "All files (*)");
            if (!path.isEmpty()) {
                filePath->setText(path);
                output->clear();
            }
        });

        connect(identifyButton, &QPushButton::clicked, this, [filePath, output]() {
            const QString path = filePath->text();
            if (path.isEmpty()) {
                output->setPlainText("[-] No file selected.");
                return;
            }

            std::vector<unsigned char> header;
            if (!readFileHeader(path.toStdString(), header)) {
                output->setPlainText("[-] Unable to read file header.");
                return;
            }

            const auto results = identifyFile(header);
            if (results.empty()) {
                output->setPlainText("[-] No matching signature found.");
                return;
            }

            QString resultText;
            for (const auto& result : results) {
                resultText += "▸ " + QString::fromStdString(result.name) + "\n";
                resultText += "  " + QString::fromStdString(result.description) + "\n\n";
            }
            output->setPlainText(resultText);
        });

        connect(clearButton, &QPushButton::clicked, this, [filePath, output]() {
            filePath->clear();
            output->clear();
        });

        layout->addWidget(backButton, 0, Qt::AlignLeft);
        layout->addWidget(title);
        layout->addWidget(description);
        layout->addSpacing(10);
        layout->addWidget(fileLabel);
        layout->addWidget(filePath);
        layout->addWidget(browseButton, 0, Qt::AlignLeft);
        layout->addLayout(actions);
        layout->addWidget(outputLabel);
        layout->addWidget(output);
        layout->addStretch();

        return makeScrollable(content);
    }

    QWidget *createModulePage(const QString &titleText, const QString &description,
                              const QStringList &modules,
                              std::function<void(int)> onModuleSelected = {}) {
        auto *content = new QWidget;
        auto *layout = new QVBoxLayout(content);
        layout->setContentsMargins(36, 30, 36, 36);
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
            QString status = (titleText == "Foundations" && i <= 3) ? "ONLINE" : "LOCKED";
            auto *card = createToolCard(modules[i], "Security utility module.",
                                        titleText.toUpper(), status);

            grid->addWidget(card, i / 2, i % 2);

            if (onModuleSelected) {
                auto *button = card->findChild<QPushButton*>();
                if (button) {
                    connect(button, &QPushButton::clicked, this,
                            [onModuleSelected, i]() { onModuleSelected(i); });
                }
            }
        }

        layout->addLayout(grid);
        layout->addStretch();
        return makeScrollable(content);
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
        sidebar->setFixedWidth(228);

        auto *sideLayout = new QVBoxLayout(sidebar);
        sideLayout->setContentsMargins(16, 24, 16, 18);
        sideLayout->setSpacing(6);

        auto *logo = new QLabel("KRYPTONSEC");
        logo->setObjectName("logo");

        auto *logoSub = new QLabel("SECURITY ARSENAL");
        logoSub->setObjectName("logoSub");

        sideLayout->addWidget(logo);
        sideLayout->addWidget(logoSub);
        sideLayout->addSpacing(32);

        auto *workspace = new QLabel("WORKSPACE");
        workspace->setObjectName("section");
        sideLayout->addWidget(workspace);
        sideLayout->addWidget(createNav("⌂  Command Center", 0));

        sideLayout->addSpacing(18);

        auto *categories = new QLabel("MODULES");
        categories->setObjectName("section");
        sideLayout->addWidget(categories);

        sideLayout->addWidget(createNav("◈  Foundations", 1));
        sideLayout->addWidget(createNav("⌁  Networking", 2));
        sideLayout->addWidget(createNav("⚙  System", 3));

        sideLayout->addStretch();
        sideLayout->addWidget(createNav("⚙  Settings", 4));

        // Main area
        auto *mainArea = new QWidget;
        mainArea->setObjectName("mainArea");

        auto *mainLayout = new QVBoxLayout(mainArea);
        mainLayout->setContentsMargins(0, 0, 0, 0);
        mainLayout->setSpacing(0);

        // Topbar
        auto *topbar = new QFrame;
        topbar->setObjectName("topbar");
        topbar->setFixedHeight(56);

        auto *topLayout = new QHBoxLayout(topbar);
        topLayout->setContentsMargins(28, 0, 28, 0);

        auto *breadcrumb = new QLabel("KRYPTONSEC  //  OPERATIONAL");
        breadcrumb->setObjectName("muted");
        breadcrumb->setStyleSheet("font-size: 11px; letter-spacing: 1px;");

        auto *search = new QLineEdit;
        search->setPlaceholderText("Search modules...");
        search->setMaximumWidth(210);

        auto *status = new QLabel("●  SYSTEM ONLINE");
        status->setStyleSheet(
            "color: #4ADE80; font-size: 11px; font-weight: 700; letter-spacing: 0.5px;"
        );

        topLayout->addWidget(breadcrumb);
        topLayout->addStretch();
        topLayout->addWidget(search);
        topLayout->addSpacing(18);
        topLayout->addWidget(status);

        // Pages
        pages = new QStackedWidget;

        pages->addWidget(createDashboard()); // 0

        pages->addWidget(createModulePage(
            "Foundations",
            "Core cryptographic and analysis primitives.",
            {"Caesar Cipher", "Base64 Encoder", "Hash Identifier", "File Identifier"},
            [this](int moduleIndex) {
                switch (moduleIndex) {
                    case 0: pages->setCurrentIndex(5); break;
                    case 1: pages->setCurrentIndex(6); break;
                    case 2: pages->setCurrentIndex(7); break;
                    case 3: pages->setCurrentIndex(8); break;
                }
            }
        )); // 1

        pages->addWidget(createModulePage(
            "Networking",
            "Network reconnaissance and communication tools.",
            {"Port Scanner", "TCP Client", "TCP Server"}
        )); // 2

        pages->addWidget(createModulePage(
            "System",
            "Host inspection and low-level utilities.",
            {"Process Manager", "File Analyzer"}
        )); // 3

        pages->addWidget(createModulePage(
            "Settings",
            "Application configuration.",
            {"Appearance", "About KryptonSec"}
        )); // 4

        pages->addWidget(createCaesarPage());          // 5
        pages->addWidget(createBase64Page());          // 6
        pages->addWidget(createHashIdentifierPage());  // 7
        pages->addWidget(createFileIdentifierPage());  // 8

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