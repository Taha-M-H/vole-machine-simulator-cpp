#include "MainWindow.h"
#include "Common.h"

#include <QAction>
#include <QApplication>
#include <QCloseEvent>
#include <QComboBox>
#include <QDialog>
#include <QDir>
#include <QDragEnterEvent>
#include <QDropEvent>
#include <QFileDialog>
#include <QFileInfo>
#include <QFontDatabase>
#include <QFrame>
#include <QGridLayout>
#include <QHBoxLayout>
#include <QHeaderView>
#include <QLabel>
#include <QLineEdit>
#include <QMenuBar>
#include <QMessageBox>
#include <QMimeData>
#include <QPlainTextEdit>
#include <QPushButton>
#include <QRegularExpression>
#include <QRegularExpressionValidator>
#include <QSignalBlocker>
#include <QSlider>
#include <QStackedWidget>
#include <QStatusBar>
#include <QStyledItemDelegate>
#include <QTableWidget>
#include <QTextBrowser>
#include <QUrl>
#include <QVBoxLayout>
#include <cmath>
#include <algorithm>
#include <exception>

using namespace ui;

namespace {

namespace col {
const QColor cell("#232833"), text("#e6e9ef"), dim("#566074"), accent("#4dd0c8"),
    amber("#ffb454"), green("#5bd778"), red("#ff6b6b"), blue("#5b8def"),
    cellProg("#1f3a63"), cellPC("#7a5316"), cellScr("#40306b"), flash("#34b866"),
    input("#11141a"), visitedBg("#18271f");
}

const char* kStyle = R"(
QMainWindow, QDialog { background:#14171d; }
QWidget { color:#e6e9ef; font-size:13px; }
QFrame#card { background:#1b1f27; border:1px solid #272c37; border-radius:12px; }
QFrame#regCard { background:#1f242e; border:1px solid #2a303c; border-radius:10px; }
QLabel#cardTitle { color:#6b7385; font-size:11px; font-weight:700; letter-spacing:1px; }
QLabel { background:transparent; }
QPushButton { background:#262c38; border:1px solid #333a49; border-radius:8px; padding:8px 16px; font-weight:600; }
QPushButton:hover { background:#2f3646; }
QPushButton:disabled { color:#566074; background:#1b1f27; border-color:#252a35; }
QPushButton#primary { background:#2bb3aa; color:#06201d; border:none; }
QPushButton#primary:hover { background:#3fcbc1; }
QPushButton#run { background:#2f8f4e; color:white; border:none; }
QPushButton#run:hover { background:#3aa65c; }
QPushButton#run:disabled { background:#1b1f27; color:#566074; }
QPushButton#pause { background:#c98a2b; color:#1d1200; border:none; }
QLineEdit { background:#11141a; border:1px solid #2d3340; border-radius:6px; padding:4px 8px; selection-background-color:#2bb3aa; }
QLineEdit:focus { border:1px solid #4dd0c8; }
QComboBox { background:#262c38; border:1px solid #333a49; border-radius:8px; padding:7px 12px; min-width:150px; }
QComboBox QAbstractItemView { background:#1b1f27; selection-background-color:#2bb3aa; selection-color:#06201d; }
QTableWidget { background:#14171d; gridline-color:#14171d; border:none; selection-background-color:#2bb3aa; selection-color:#06201d; }
QHeaderView::section { background:#14171d; color:#6b7385; border:none; padding:2px; font-weight:700; }
QTableCornerButton::section { background:#14171d; border:none; }
QPlainTextEdit { background:#07100a; color:#6dff9a; border:1px solid #1c2b20; border-radius:8px; padding:6px; selection-background-color:#2f8f4e; }
QSlider::groove:horizontal { height:6px; background:#2a303c; border-radius:3px; }
QSlider::sub-page:horizontal { background:#4dd0c8; border-radius:3px; }
QSlider::handle:horizontal { background:#e6e9ef; width:16px; margin:-6px 0; border-radius:8px; }
QStatusBar { color:#8a93a6; }
QMenuBar { background:#14171d; } QMenuBar::item:selected { background:#262c38; }
QMenu { background:#1b1f27; border:1px solid #2d3340; } QMenu::item:selected { background:#2bb3aa; color:#06201d; }
QToolTip { background:#262c38; color:#e6e9ef; border:1px solid #3a4152; padding:4px; }
QTextBrowser { background:#1b1f27; border:none; }
QScrollBar:vertical { background:#14171d; width:10px; margin:0; }
QScrollBar::handle:vertical { background:#333a49; border-radius:5px; min-height:24px; }
QScrollBar:horizontal { background:#14171d; height:10px; margin:0; }
QScrollBar::handle:horizontal { background:#333a49; border-radius:5px; min-width:24px; }
QScrollBar::add-line, QScrollBar::sub-line { width:0; height:0; }
QScrollBar::add-page, QScrollBar::sub-page { background:none; }
)";

// Inline editor for memory cells: two hex digits only.
class HexDelegate : public QStyledItemDelegate {
public:
    using QStyledItemDelegate::QStyledItemDelegate;
    QWidget* createEditor(QWidget* parent, const QStyleOptionViewItem&, const QModelIndex&) const override {
        auto* e = new QLineEdit(parent);
        e->setMaxLength(2);
        e->setAlignment(Qt::AlignCenter);
        e->setValidator(new QRegularExpressionValidator(QRegularExpression("[0-9A-Fa-f]{0,2}"), e));
        return e;
    }
};

QFrame* makeCard(const QString& title, QVBoxLayout*& body) {
    auto* card = new QFrame;
    card->setObjectName("card");
    auto* v = new QVBoxLayout(card);
    v->setContentsMargins(14, 12, 14, 14);
    v->setSpacing(8);
    auto* t = new QLabel(title);
    t->setObjectName("cardTitle");
    v->addWidget(t);
    body = v;
    return card;
}

QFont monoFont(int px, bool bold = false) {
    QFont f = QFontDatabase::systemFont(QFontDatabase::FixedFont);
    f.setPixelSize(px);
    f.setBold(bold);
    return f;
}

} // namespace

// =====================================================================
MainWindow::MainWindow(QWidget* parent) : QMainWindow(parent) {
    setWindowTitle("Vole Machine Simulator");
    resize(1380, 840);
    setMinimumSize(1180, 700);
    setAcceptDrops(true);
    qApp->setStyleSheet(kStyle);

    prevMem.fill(-1);
    prevReg.fill(-1);
    memFlash.fill(0.f);
    regFlash.fill(0.f);
    visited.fill(false);
    regCol.fill(0);

    auto* root = new QWidget;
    auto* v = new QVBoxLayout(root);
    v->setContentsMargins(14, 10, 14, 6);
    v->setSpacing(10);
    v->addWidget(buildTopBar());
    v->addWidget(buildBanner());

    auto* h = new QHBoxLayout;
    h->setSpacing(12);
    h->addWidget(buildProgramPane(), 4);
    h->addWidget(buildMemoryPane(), 7);
    h->addWidget(buildRightPane(), 4);
    v->addLayout(h, 1);
    setCentralWidget(root);

    buildMenus();
    fillExamples();

    connect(&runTimer, &QTimer::timeout, this, &MainWindow::tick);
    connect(&fadeTimer, &QTimer::timeout, this, &MainWindow::fadeTick);

    setState(RunState::Empty);
    setBanner(Tone::Info, "<b>Welcome!</b> Start by opening a program file (or pick an example above). "
                          "You can also drag a <b>.txt</b> file onto this window.");
    refresh();
    statusBar()->showMessage("Ready");
}

// ---------------------------------------------------------------- menus
void MainWindow::buildMenus() {
    auto* file = menuBar()->addMenu("&File");
    auto* aOpen = file->addAction("Open program…");
    aOpen->setShortcut(QKeySequence::Open);
    connect(aOpen, &QAction::triggered, this, &MainWindow::openDialog);
    auto* aRestart = file->addAction("Restart program");
    aRestart->setShortcut(QKeySequence("Ctrl+R"));
    connect(aRestart, &QAction::triggered, this, &MainWindow::restart);
    auto* aClear = file->addAction("Clear everything");
    connect(aClear, &QAction::triggered, this, &MainWindow::clearMachine);
    file->addSeparator();
    auto* aQuit = file->addAction("Quit");
    aQuit->setShortcut(QKeySequence::Quit);
    connect(aQuit, &QAction::triggered, this, &QWidget::close);

    auto* run = menuBar()->addMenu("&Run");
    auto* aStep = run->addAction("Step (one instruction)");
    aStep->setShortcut(QKeySequence("F10"));
    connect(aStep, &QAction::triggered, this, &MainWindow::stepOnce);
    auto* aRun = run->addAction("Run / Pause");
    aRun->setShortcut(QKeySequence("F5"));
    connect(aRun, &QAction::triggered, this, &MainWindow::toggleRun);

    auto* help = menuBar()->addMenu("&Help");
    auto* aHelp = help->addAction("Instruction set");
    aHelp->setShortcut(QKeySequence::HelpContents);
    connect(aHelp, &QAction::triggered, this, &MainWindow::showHelp);
}

// ------------------------------------------------------------- top bar
QWidget* MainWindow::buildTopBar() {
    auto* bar = new QFrame;
    bar->setObjectName("card");
    auto* h = new QHBoxLayout(bar);
    h->setContentsMargins(14, 10, 14, 10);
    h->setSpacing(10);

    openBtn = new QPushButton("Open program…");
    openBtn->setObjectName("primary");
    openBtn->setToolTip("Choose a program file (Ctrl+O)");
    connect(openBtn, &QPushButton::clicked, this, &MainWindow::openDialog);

    examples = new QComboBox;
    examples->setToolTip("Quickly load one of the example programs");

    auto* addrLbl = new QLabel("Load at address 0x");
    addrEdit = new QLineEdit("00");
    addrEdit->setFixedWidth(48);
    addrEdit->setAlignment(Qt::AlignCenter);
    addrEdit->setMaxLength(2);
    addrEdit->setFont(monoFont(14, true));
    addrEdit->setValidator(new QRegularExpressionValidator(QRegularExpression("[0-9A-Fa-f]{0,2}"), addrEdit));
    addrEdit->setToolTip("Where in memory the program is placed. Must be even (00, 02, 04 … FE).");

    stepBtn = new QPushButton("⏭  Step");
    stepBtn->setToolTip("Run exactly one instruction (F10)");
    connect(stepBtn, &QPushButton::clicked, this, &MainWindow::stepOnce);

    runBtn = new QPushButton("▶  Run");
    runBtn->setObjectName("run");
    runBtn->setToolTip("Run the whole program (F5)");
    connect(runBtn, &QPushButton::clicked, this, &MainWindow::toggleRun);

    restartBtn = new QPushButton("↺  Restart");
    restartBtn->setToolTip("Reload the program from the file and start over (Ctrl+R)");
    connect(restartBtn, &QPushButton::clicked, this, &MainWindow::restart);

    speed = new QSlider(Qt::Horizontal);
    speed->setRange(0, 3);
    speed->setValue(1);
    speed->setFixedWidth(110);
    speedLbl = new QLabel;
    speedLbl->setFixedWidth(60);
    auto updSpeed = [this](int) {
        static const char* names[] = {"Slow", "Medium", "Fast", "Max"};
        speedLbl->setText(names[speed->value()]);
        if (runTimer.isActive()) startRun();
    };
    connect(speed, &QSlider::valueChanged, this, updSpeed);
    speedLbl->setText("Medium");

    badge = new QLabel;
    badge->setAlignment(Qt::AlignCenter);
    badge->setFixedWidth(120);

    h->addWidget(openBtn);
    h->addWidget(examples);
    h->addWidget(addrLbl);
    h->addWidget(addrEdit);
    h->addSpacing(16);
    h->addWidget(stepBtn);
    h->addWidget(runBtn);
    h->addWidget(restartBtn);
    h->addSpacing(8);
    h->addWidget(new QLabel("Speed"));
    h->addWidget(speed);
    h->addWidget(speedLbl);
    h->addStretch(1);
    h->addWidget(badge);
    return bar;
}

QWidget* MainWindow::buildBanner() {
    banner = new QFrame;
    auto* h = new QHBoxLayout(banner);
    h->setContentsMargins(16, 10, 12, 10);
    bannerLabel = new QLabel;
    bannerLabel->setWordWrap(true);
    bannerLabel->setTextFormat(Qt::RichText);
    btnAgain = new QPushButton("Run again");
    btnOther = new QPushButton("Open another program…");
    btnRestart = new QPushButton("Restart");
    connect(btnAgain, &QPushButton::clicked, this, &MainWindow::restart);
    connect(btnOther, &QPushButton::clicked, this, &MainWindow::openDialog);
    connect(btnRestart, &QPushButton::clicked, this, &MainWindow::restart);
    h->addWidget(bannerLabel, 1);
    h->addWidget(btnAgain);
    h->addWidget(btnOther);
    h->addWidget(btnRestart);
    return banner;
}

// -------------------------------------------------------- program pane
QWidget* MainWindow::buildProgramPane() {
    auto* w = new QWidget;
    auto* v = new QVBoxLayout(w);
    v->setContentsMargins(0, 0, 0, 0);
    v->setSpacing(12);

    QVBoxLayout* body;
    auto* listCard = makeCard("PROGRAM  ·  double-click a line to move the PC there", body);
    progStack = new QStackedWidget;

    auto* empty = new QWidget;
    auto* ev = new QVBoxLayout(empty);
    ev->addStretch(1);
    auto* big = new QLabel("No program yet");
    big->setAlignment(Qt::AlignCenter);
    big->setStyleSheet("font-size:20px;font-weight:700;color:#8a93a6;");
    auto* small = new QLabel("Open a program file, choose an example,\nor drop a .txt file here.");
    small->setAlignment(Qt::AlignCenter);
    small->setStyleSheet("color:#6b7385;");
    auto* emptyBtn = new QPushButton("Open program…");
    emptyBtn->setObjectName("primary");
    connect(emptyBtn, &QPushButton::clicked, this, &MainWindow::openDialog);
    ev->addWidget(big);
    ev->addWidget(small);
    ev->addSpacing(8);
    ev->addWidget(emptyBtn, 0, Qt::AlignHCenter);
    ev->addStretch(2);
    progStack->addWidget(empty);

    progTable = new QTableWidget(0, 5);
    progTable->setHorizontalHeaderLabels({"", "Addr", "Code", "Does", "What happens"});
    progTable->verticalHeader()->hide();
    progTable->setSelectionMode(QAbstractItemView::NoSelection);
    progTable->setEditTriggers(QAbstractItemView::NoEditTriggers);
    progTable->setFocusPolicy(Qt::NoFocus);
    progTable->setShowGrid(false);
    progTable->verticalHeader()->setDefaultSectionSize(30);
    auto* hh = progTable->horizontalHeader();
    hh->setSectionResizeMode(0, QHeaderView::Fixed);
    hh->setSectionResizeMode(1, QHeaderView::Fixed);
    hh->setSectionResizeMode(2, QHeaderView::Fixed);
    hh->setSectionResizeMode(3, QHeaderView::Fixed);
    hh->setSectionResizeMode(4, QHeaderView::Stretch);
    progTable->setColumnWidth(0, 26);
    progTable->setColumnWidth(1, 44);
    progTable->setColumnWidth(2, 54);
    progTable->setColumnWidth(3, 74);
    progTable->setFont(monoFont(13));
    connect(progTable, &QTableWidget::cellDoubleClicked, this, [this](int row, int) {
        const int a = listStart + row * 2;
        machine.setPC(static_cast<uint8_t>(a));
        statusBar()->showMessage("PC moved to " + hex2(a), 4000);
        refresh();
    });
    progStack->addWidget(progTable);
    body->addWidget(progStack, 1);
    v->addWidget(listCard, 1);

    // inspector
    QVBoxLayout* ib;
    auto* insp = makeCard("NEXT INSTRUCTION", ib);
    inspTitle = insp->findChild<QLabel*>("cardTitle");

    auto* pipe = new QHBoxLayout;
    pipe->setSpacing(6);
    const char* names[3] = {"1  FETCH", "2  DECODE", "3  EXECUTE"};
    for (int i = 0; i < 3; ++i) {
        chips[i] = new QLabel(names[i]);
        chips[i]->setAlignment(Qt::AlignCenter);
        pipe->addWidget(chips[i], 1);
    }
    ib->addLayout(pipe);
    inspFields = new QLabel;
    inspFields->setAlignment(Qt::AlignCenter);
    inspFields->setFont(monoFont(13));
    inspText = new QLabel;
    inspText->setWordWrap(true);
    inspText->setStyleSheet("font-size:14px;");
    inspLast = new QLabel;
    inspLast->setStyleSheet("color:#6b7385;");
    inspLast->setWordWrap(true);
    ib->addWidget(inspFields);
    ib->addWidget(inspText);
    ib->addWidget(inspLast);
    v->addWidget(insp);
    setChip(-1);
    return w;
}

// --------------------------------------------------------- memory pane
QWidget* MainWindow::buildMemoryPane() {
    QVBoxLayout* body;
    auto* card = makeCard("MEMORY  ·  256 bytes  ·  double-click a cell to change it", body);

    memTable = new QTableWidget(16, 16);
    QStringList cols, rows;
    for (int i = 0; i < 16; ++i) {
        cols << hex1(i);
        rows << hex1(i) + "0";
    }
    memTable->setHorizontalHeaderLabels(cols);
    memTable->setVerticalHeaderLabels(rows);
    memTable->horizontalHeader()->setMinimumSectionSize(20);
    memTable->horizontalHeader()->setSectionResizeMode(QHeaderView::Stretch);
    memTable->verticalHeader()->setMinimumSectionSize(16);
    memTable->setHorizontalScrollBarPolicy(Qt::ScrollBarAlwaysOff);
    memTable->verticalHeader()->setSectionResizeMode(QHeaderView::Stretch);
    memTable->setEditTriggers(QAbstractItemView::DoubleClicked | QAbstractItemView::EditKeyPressed);
    memTable->setItemDelegate(new HexDelegate(memTable));
    memTable->setFont(monoFont(14, true));
    memTable->setSelectionMode(QAbstractItemView::SingleSelection);
    for (int a = 0; a < 256; ++a) {
        auto* it = new QTableWidgetItem("00");
        it->setTextAlignment(Qt::AlignCenter);
        if (a == 0xFF) it->setFlags(it->flags() & ~Qt::ItemIsEditable);
        memTable->setItem(a >> 4, a & 15, it);
    }
    connect(memTable, &QTableWidget::itemChanged, this, &MainWindow::memoryEdited);
    body->addWidget(memTable, 1);

    auto* legend = new QLabel(
        "<span style='color:#5b8def'>■</span> program &nbsp;&nbsp;"
        "<span style='color:#ffb454'>■</span> next instruction (PC) &nbsp;&nbsp;"
        "<span style='color:#5bd778'>■</span> just changed &nbsp;&nbsp;"
        "<span style='color:#b48cff'>■</span> FF = screen");
    legend->setStyleSheet("color:#8a93a6;");
    body->addWidget(legend);
    return card;
}

// ---------------------------------------------------------- right pane
QWidget* MainWindow::buildRightPane() {
    auto* w = new QWidget;
    auto* v = new QVBoxLayout(w);
    v->setContentsMargins(0, 0, 0, 0);
    v->setSpacing(12);

    QVBoxLayout* cb;
    auto* cpu = makeCard("CPU", cb);
    auto* ch = new QHBoxLayout;
    ch->setSpacing(10);
    auto* pcLbl = new QLabel("PC");
    pcLbl->setToolTip("Program Counter: the address of the next instruction. Type a new even address to change it.");
    pcEdit = new QLineEdit("00");
    pcEdit->setFixedWidth(62);
    pcEdit->setAlignment(Qt::AlignCenter);
    pcEdit->setMaxLength(2);
    pcEdit->setFont(monoFont(20, true));
    pcEdit->setValidator(new QRegularExpressionValidator(QRegularExpression("[0-9A-Fa-f]{0,2}"), pcEdit));
    pcEdit->setToolTip(pcLbl->toolTip());
    connect(pcEdit, &QLineEdit::editingFinished, this, &MainWindow::pcEdited);
    auto* irCap = new QLabel("IR");
    irCap->setToolTip("Instruction Register: the instruction that was fetched last.");
    irLabel = new QLabel("0000");
    irLabel->setFont(monoFont(20, true));
    irLabel->setToolTip(irCap->toolTip());
    ch->addWidget(pcLbl);
    ch->addWidget(pcEdit);
    ch->addSpacing(20);
    ch->addWidget(irCap);
    ch->addWidget(irLabel);
    ch->addStretch(1);
    cb->addLayout(ch);
    v->addWidget(cpu);

    QVBoxLayout* rb;
    auto* regs = makeCard("REGISTERS  ·  click a value to change it", rb);
    auto* grid = new QGridLayout;
    grid->setSpacing(8);
    for (int i = 0; i < 16; ++i) {
        auto* c = new QFrame;
        c->setObjectName("regCard");
        auto* cv = new QVBoxLayout(c);
        cv->setContentsMargins(8, 6, 8, 6);
        cv->setSpacing(2);
        auto* name = new QLabel("R" + hex1(i));
        name->setStyleSheet("color:#8a93a6;font-weight:700;");
        if (i == 0) name->setToolTip("R0 is special: a Jump compares its register with R0.");
        regEdit[i] = new QLineEdit("00");
        regEdit[i]->setAlignment(Qt::AlignCenter);
        regEdit[i]->setMaxLength(2);
        regEdit[i]->setFont(monoFont(18, true));
        regEdit[i]->setMinimumHeight(32);
        regEdit[i]->setValidator(new QRegularExpressionValidator(QRegularExpression("[0-9A-Fa-f]{0,2}"), regEdit[i]));
        connect(regEdit[i], &QLineEdit::editingFinished, this, [this, i] { registerEdited(i); });
        regDec[i] = new QLabel("0");
        regDec[i]->setAlignment(Qt::AlignCenter);
        regDec[i]->setStyleSheet("color:#6b7385;font-size:11px;");
        cv->addWidget(name);
        cv->addWidget(regEdit[i]);
        cv->addWidget(regDec[i]);
        grid->addWidget(c, i / 4, i % 4);
    }
    rb->addLayout(grid);
    v->addWidget(regs);

    QVBoxLayout* sb;
    auto* scr = makeCard("SCREEN  ·  what the program prints", sb);
    screenView = new QPlainTextEdit;
    screenView->setReadOnly(true);
    screenView->setFont(monoFont(16, true));
    screenView->setMinimumHeight(90);
    screenBytes = new QLabel;
    screenBytes->setStyleSheet("color:#6b7385;font-size:11px;");
    screenBytes->setWordWrap(true);
    sb->addWidget(screenView, 1);
    sb->addWidget(screenBytes);
    v->addWidget(scr, 1);
    return w;
}

void MainWindow::fillExamples() {
    examples->addItem("Examples…");
    QStringList dirs;
#ifdef PROGRAMS_DIR
    dirs << QString(PROGRAMS_DIR);
#endif
    dirs << QCoreApplication::applicationDirPath() + "/programs" << QDir::currentPath() + "/programs";
    for (const QString& d : dirs) {
        QDir dir(d);
        if (!dir.exists()) continue;
        const QStringList files = dir.entryList({"*.txt"}, QDir::Files, QDir::Name);
        if (files.isEmpty()) continue;
        for (const QString& f : files) examples->addItem(f, dir.absoluteFilePath(f));
        break;
    }
    connect(examples, QOverload<int>::of(&QComboBox::activated), this, [this](int i) {
        if (i > 0) loadFile(examples->itemData(i).toString(), parseAddr());
    });
}

// ======================================================== user actions
int MainWindow::parseAddr() const {
    bool ok = false;
    const int a = addrEdit->text().toInt(&ok, 16);
    return ok ? a : -1;
}

void MainWindow::openDialog() {
    const QString startDir = lastFile.isEmpty() ? QDir::currentPath() : QFileInfo(lastFile).absolutePath();
    const QString path = QFileDialog::getOpenFileName(this, "Open a Vole program", startDir,
                                                      "Program files (*.txt);;All files (*)");
    if (path.isEmpty()) return;
    QSignalBlocker b(examples);
    examples->setCurrentIndex(0);
    loadFile(path, parseAddr());
}

bool MainWindow::openFile(const QString& path) { return loadFile(path, parseAddr()); }

bool MainWindow::loadFile(const QString& path, int addr) {
    pauseRun();
    if (addr < 0) {
        setBanner(Tone::Bad, "Type the start address as hexadecimal, for example <b>00</b> or <b>10</b>.");
        return false;
    }
    if (addr & 1) {
        setBanner(Tone::Bad, "The start address must be <b>even</b> (00, 02, 04 … FE) because every instruction takes 2 bytes.");
        return false;
    }

    QString problem;
    LoadResult res = LoadResult::FILE_ERROR;
    try {
        res = machine.loadProgram(path.toLocal8Bit().toStdString(), static_cast<uint8_t>(addr));
    } catch (const std::exception&) {
        problem = "That file contains text that isn't hexadecimal. Each line should look like <b>2005</b> or <b>C000</b>.";
    }

    visited.fill(false);
    hasLast = false;
    programLoaded = false;

    if (problem.isEmpty()) {
        switch (res) {
        case LoadResult::OK: break;
        case LoadResult::FILE_ERROR: problem = "Couldn't open that file."; break;
        case LoadResult::ODD_ADDRESS: problem = "The start address must be even."; break;
        case LoadResult::TOO_LARGE: problem = "That program doesn't fit in memory from this address. Try a lower start address."; break;
        }
    }
    if (!problem.isEmpty()) {
        setState(RunState::Empty);
        refresh();
        setBanner(Tone::Bad, "<b>Couldn't load the program.</b> " + problem);
        return false;
    }

    lastFile = path;
    loadAddr = addr;
    const RAM& ram = machine.getRAM();
    int last = -1;
    for (int a = addr; a < 0xFF; ++a)
        if (ram.read(static_cast<uint8_t>(a)) != 0) last = a;
    int end = last < 0 ? addr : last + 1;
    if (end & 1) ++end;
    progEnd = end;
    listStart = addr;
    listEnd = end > addr ? end : addr + 2;
    programLoaded = true;

    rebuildProgramTable();
    progStack->setCurrentIndex(1);
    setWindowTitle("Vole Machine Simulator — " + QFileInfo(path).fileName());
    setState(RunState::Ready);
    refresh();
    setBanner(Tone::Info,
              QString("Loaded <b>%1</b> at address <b>%2</b> (%3 instructions). "
                      "Press <b>Step</b> to run one instruction at a time, or <b>Run</b> to run it all.")
                  .arg(QFileInfo(path).fileName()).arg(hex2(addr)).arg((progEnd - addr) / 2));
    return true;
}

void MainWindow::restart() {
    if (!lastFile.isEmpty()) loadFile(lastFile, loadAddr);
    else clearMachine();
}

void MainWindow::clearMachine() {
    pauseRun();
    machine.reset();
    visited.fill(false);
    hasLast = false;
    programLoaded = false;
    lastFile.clear();
    progStack->setCurrentIndex(0);
    setWindowTitle("Vole Machine Simulator");
    setState(RunState::Empty);
    refresh();
    setBanner(Tone::Info, "Everything was cleared. Open a program to begin.");
}

StepResult MainWindow::stepCore() {
    const int pcBefore = machine.getCPU().getPC();
    const StepResult r = machine.step();
    lastAddr = pcBefore;
    lastIR = machine.getCPU().getIR();
    hasLast = true;
    if (r != StepResult::INVALID_INSTRUCTION) visited[pcBefore] = true;
    return r;
}

void MainWindow::handleResult(StepResult r) {
    const CPUState st = machine.getCPU().getState();
    switch (r) {
    case StepResult::OK:
        break;
    case StepResult::HALTED:
        runTimer.stop();
        setState(RunState::Halted);
        setBanner(Tone::Good, "<b>Program finished.</b> The machine reached HALT. "
                              "Look at the Screen and the Registers to see the result.", true, true, false);
        break;
    case StepResult::INVALID_INSTRUCTION:
        runTimer.stop();
        setState(RunState::Error);
        setBanner(Tone::Bad, QString("<b>Stopped: invalid instruction %1</b> at address %2. "
                                     "Double-click a memory cell to fix it and Step again, or Restart.")
                                 .arg(hex4(st.ir)).arg(hex2(st.pc)), false, false, true);
        break;
    case StepResult::INVALID_BRANCH_TARGET:
        runTimer.stop();
        setState(RunState::Error);
        setBanner(Tone::Bad, QString("<b>Stopped: invalid jump.</b> The instruction %1 tries to jump to an odd address. "
                                     "Jump targets must be even.").arg(hex4(st.ir)), false, false, true);
        break;
    }
}

void MainWindow::stepOnce() {
    if (state == RunState::Halted || state == RunState::Running) return;
    const StepResult r = stepCore();
    handleResult(r);
    if (r == StepResult::OK) {
        setState(RunState::Paused);
        setBanner(Tone::Info, "Paused. <b>Step</b> to run the next instruction, or <b>Run</b> to finish the program.");
    }
    refresh();
    animatePipeline();
}

void MainWindow::toggleRun() {
    if (state == RunState::Running) {
        pauseRun();
        setBanner(Tone::Info, "Paused. <b>Step</b> to go on one instruction at a time, or <b>Run</b> to continue.");
        refresh();
    } else if (state != RunState::Halted) {
        startRun();
    }
}

int MainWindow::speedIndex() const { return speed->value(); }

void MainWindow::startRun() {
    static const int interval[] = {600, 200, 40, 16};
    runTimer.start(interval[speedIndex()]);
    if (state != RunState::Running) {
        setState(RunState::Running);
        setBanner(Tone::Info, "Running… press <b>Pause</b> to stop at any time.");
    }
}

void MainWindow::pauseRun() {
    runTimer.stop();
    if (state == RunState::Running) setState(RunState::Paused);
}

void MainWindow::tick() {
    const int n = speedIndex() == 3 ? 20000 : 1;
    for (int i = 0; i < n; ++i) {
        const StepResult r = stepCore();
        if (r != StepResult::OK) {
            handleResult(r);
            break;
        }
    }
    refresh();
    if (speedIndex() <= 1) animatePipeline();
}

void MainWindow::memoryEdited(QTableWidgetItem* it) {
    const int a = it->row() * 16 + it->column();
    bool ok = false;
    const int v = it->text().toInt(&ok, 16);
    if (ok && v >= 0 && v <= 255) {
        machine.setMemoryCell(static_cast<uint8_t>(a), static_cast<uint8_t>(v));
        statusBar()->showMessage("Memory cell " + hex2(a) + " set to " + hex2(v), 4000);
    }
    refresh();
}

void MainWindow::registerEdited(int i) {
    bool ok = false;
    const int v = regEdit[i]->text().toInt(&ok, 16);
    if (ok && v >= 0 && v <= 255 && v != lastState.registers[i]) {
        machine.setRegister(static_cast<uint8_t>(i), static_cast<uint8_t>(v));
        statusBar()->showMessage("Register R" + hex1(i) + " set to " + hex2(v), 4000);
    }
    regEdit[i]->setText(hex2(machine.getCPU().getState().registers[i]));
    refresh();
}

void MainWindow::pcEdited() {
    bool ok = false;
    const int v = pcEdit->text().toInt(&ok, 16);
    if (ok && v != lastState.pc) {
        if (v & 1) {
            statusBar()->showMessage("The PC must be an even address.", 5000);
        } else {
            machine.setPC(static_cast<uint8_t>(v));
            statusBar()->showMessage("PC set to " + hex2(v), 4000);
        }
    }
    pcEdit->setText(hex2(machine.getCPU().getPC()));
    refresh();
}

void MainWindow::showHelp() {
    QDialog dlg(this);
    dlg.setWindowTitle("Instruction set");
    dlg.resize(620, 520);
    auto* v = new QVBoxLayout(&dlg);
    auto* tb = new QTextBrowser;
    tb->setHtml(
        "<h3 style='color:#4dd0c8'>Every instruction is 4 hex digits</h3>"
        "<p style='color:#8a93a6'>R, S, T are register numbers (0–F). XY is a byte (00–FF).</p>"
        "<table cellpadding='6' style='font-size:14px'>"
        "<tr><td><b>1RXY</b></td><td>Load register R from memory cell XY</td></tr>"
        "<tr><td><b>2RXY</b></td><td>Put the value XY into register R</td></tr>"
        "<tr><td><b>3RXY</b></td><td>Store register R into memory cell XY (XY = FF prints on the screen)</td></tr>"
        "<tr><td><b>40RS</b></td><td>Copy register R into register S</td></tr>"
        "<tr><td><b>5RST</b></td><td>R = S + T (whole numbers)</td></tr>"
        "<tr><td><b>6RST</b></td><td>R = S + T (floating point)</td></tr>"
        "<tr><td><b>7RST</b></td><td>R = S OR T</td></tr>"
        "<tr><td><b>8RST</b></td><td>R = S AND T</td></tr>"
        "<tr><td><b>9RST</b></td><td>R = S XOR T</td></tr>"
        "<tr><td><b>AR0X</b></td><td>Rotate register R right by X steps</td></tr>"
        "<tr><td><b>BRXY</b></td><td>If R equals R0, jump to address XY</td></tr>"
        "<tr><td><b>C000</b></td><td>Halt (stop)</td></tr></table>"
        "<h3 style='color:#4dd0c8'>How the machine works</h3>"
        "<p><b>Fetch</b> the 2 bytes at the PC → <b>Decode</b> them → <b>Execute</b> → PC moves 2 bytes on.</p>");
    v->addWidget(tb);
    auto* ok = new QPushButton("Close");
    connect(ok, &QPushButton::clicked, &dlg, &QDialog::accept);
    v->addWidget(ok, 0, Qt::AlignRight);
    dlg.exec();
}

// ============================================================ viewing
void MainWindow::setState(RunState s) {
    state = s;
    struct Look { const char* text; const char* color; };
    Look look{"", ""};
    switch (s) {
    case RunState::Empty:   look = {"NO PROGRAM", "#566074"}; break;
    case RunState::Ready:   look = {"READY", "#5b8def"}; break;
    case RunState::Running: look = {"RUNNING", "#5bd778"}; break;
    case RunState::Paused:  look = {"PAUSED", "#ffb454"}; break;
    case RunState::Halted:  look = {"HALTED ✓", "#5bd778"}; break;
    case RunState::Error:   look = {"ERROR", "#ff6b6b"}; break;
    }
    badge->setText(look.text);
    badge->setStyleSheet(QString("font-weight:800;letter-spacing:1px;padding:7px;border-radius:8px;"
                                 "color:%1;border:1px solid %1;").arg(look.color));
    const bool running = (s == RunState::Running);
    const bool done = (s == RunState::Halted);
    runBtn->setText(running ? "⏸  Pause" : "▶  Run");
    runBtn->setObjectName(running ? "pause" : "run");
    runBtn->style()->unpolish(runBtn);
    runBtn->style()->polish(runBtn);
    runBtn->setEnabled(!done);
    stepBtn->setEnabled(!done && !running);
    restartBtn->setEnabled(!lastFile.isEmpty());
}

void MainWindow::setBanner(Tone t, const QString& html, bool again, bool other, bool restartBtn) {
    const char* c = t == Tone::Good ? "#5bd778" : t == Tone::Bad ? "#ff6b6b" : "#4dd0c8";
    const QColor bg = mix(QColor("#14171d"), QColor(c), 0.12);
    banner->setStyleSheet(QString("QFrame{background:%1;border:1px solid %2;border-left:5px solid %2;border-radius:10px;}"
                                  "QLabel{border:none;background:transparent;font-size:14px;}")
                              .arg(bg.name(), c));
    bannerLabel->setText(html);
    btnAgain->setVisible(again);
    btnOther->setVisible(other);
    btnRestart->setVisible(restartBtn);
}

void MainWindow::setChip(int idx) {
    for (int i = 0; i < 3; ++i) {
        const bool on = (i == idx);
        chips[i]->setStyleSheet(QString("padding:6px;border-radius:8px;font-weight:700;font-size:11px;"
                                        "background:%1;color:%2;")
                                    .arg(on ? "#4dd0c8" : "#242a35", on ? "#06201d" : "#6b7385"));
    }
}

void MainWindow::animatePipeline() {
    for (int i = 0; i < 3; ++i)
        QTimer::singleShot(i * 130, this, [this, i] { setChip(i); });
    QTimer::singleShot(3 * 130 + 100, this, [this] { setChip(-1); });
}

void MainWindow::rebuildProgramTable() {
    const int rows = (listEnd - listStart) / 2;
    QSignalBlocker b(progTable);
    progTable->setRowCount(rows);
    for (int r = 0; r < rows; ++r)
        for (int c = 0; c < 5; ++c) {
            auto* it = new QTableWidgetItem;
            it->setFlags(Qt::ItemIsEnabled);
            if (c < 3) it->setTextAlignment(Qt::AlignCenter);
            progTable->setItem(r, c, it);
        }
}

void MainWindow::updateProgramRows() {
    if (!programLoaded) return;
    const RAM& ram = machine.getRAM();
    const int rows = (listEnd - listStart) / 2;
    const int pc = lastState.pc;
    QSignalBlocker b(progTable);
    for (int r = 0; r < rows; ++r) {
        const int a = listStart + r * 2;
        const int raw = (ram.read(static_cast<uint8_t>(a)) << 8) | ram.read(static_cast<uint8_t>(a + 1));
        const Instruction ins(static_cast<uint16_t>(raw));
        const Desc d = describe(ins);
        const bool isPC = (a == pc) && state != RunState::Halted;
        QColor bg = isPC ? col::cellPC : visited[a] ? col::visitedBg : col::cell.darker(135);
        QColor fg = ins.isValid() ? col::text : col::red;
        const QString texts[5] = {isPC ? "▶" : visited[a] ? "✓" : "", hex2(a), hex4(raw), d.name, d.shortText};
        for (int c = 0; c < 5; ++c) {
            auto* it = progTable->item(r, c);
            if (!it) continue;
            it->setText(texts[c]);
            it->setBackground(bg);
            it->setForeground(c == 0 ? (isPC ? col::amber : col::green) : fg);
            it->setToolTip(d.longText);
        }
    }
    if (pc >= listStart && pc < listEnd && !(pc & 1))
        progTable->scrollToItem(progTable->item((pc - listStart) / 2, 0), QAbstractItemView::EnsureVisible);
}

void MainWindow::updateInspector() {
    const RAM& ram = machine.getRAM();
    const int pc = lastState.pc;
    const int raw = (ram.read(static_cast<uint8_t>(pc)) << 8) | ram.read(static_cast<uint8_t>(pc + 1));
    const Instruction ins(static_cast<uint16_t>(raw));
    const Desc d = describe(ins);
    if (state == RunState::Halted) {
        inspTitle->setText("NEXT INSTRUCTION");
        inspFields->setText("<span style='font-size:22px;color:#5bd778;'>✓ finished</span>");
        inspText->setText("The machine has halted, so there is nothing left to run. Use <b>Restart</b> to run it again.");
    } else {
        inspTitle->setText(QString("NEXT INSTRUCTION  ·  address %1").arg(hex2(pc)));
        inspFields->setText(fieldsHtml(ins));
        inspText->setText(QString("<b style='color:#4dd0c8'>%1</b> — %2").arg(d.name, d.longText));
    }
    if (hasLast) {
        const Desc ld = describe(Instruction(static_cast<uint16_t>(lastIR)));
        inspLast->setText(QString("Last executed: %1 at %2  →  %3").arg(hex4(lastIR), hex2(lastAddr), ld.shortText));
    } else {
        inspLast->setText("Nothing executed yet.");
    }
}

void MainWindow::refresh() {
    lastState = machine.getCPU().getState();
    const RAM& ram = machine.getRAM();
    bool anyFlash = false;

    {
        QSignalBlocker blk(memTable);
        for (int a = 0; a < 256; ++a) {
            const int v = ram.read(static_cast<uint8_t>(a));
            if (v == prevMem[a]) continue;
            if (!firstRefresh && a != 0xFF) { memFlash[a] = 1.f; anyFlash = true; }
            prevMem[a] = v;
            auto* it = memTable->item(a >> 4, a & 15);
            if (a == 0xFF) {
                it->setText("▣");
                it->setToolTip("Cell FF is the screen: storing here prints on the Screen.");
            } else {
                it->setText(hex2(v));
                it->setToolTip(QString("Address %1  ·  value %2  ·  decimal %3").arg(hex2(a), hex2(v)).arg(v));
            }
        }
    }

    for (int i = 0; i < 16; ++i) {
        const int v = lastState.registers[i];
        if (v != prevReg[i]) {
            if (!firstRefresh) { regFlash[i] = 1.f; anyFlash = true; }
            prevReg[i] = v;
            if (!regEdit[i]->hasFocus()) regEdit[i]->setText(hex2(v));
            QString dec = QString::number(v);
            if (v >= 32 && v < 127) dec += QString("  '%1'").arg(QChar(v));
            regDec[i]->setText(dec);
            const int sign = (v >> 7) & 1, ex = (v >> 4) & 7, mant = v & 15;
            const double f = (sign ? -1.0 : 1.0) * (mant / 16.0) * std::pow(2.0, ex - 4);
            regDec[i]->setToolTip(QString("decimal %1  ·  as a Vole float ≈ %2").arg(v).arg(f));
        }
    }

    if (!pcEdit->hasFocus()) pcEdit->setText(hex2(lastState.pc));
    irLabel->setText(hex4(lastState.ir));

    // screen
    const std::string raw = machine.getScreen().getOutput();
    QString shown;
    QString bytes;
    for (unsigned char c : raw) {
        shown += (c == '\n') ? QChar('\n') : (c >= 32 && c < 127) ? QChar(c) : QChar(0x00B7);
    }
    const size_t from = raw.size() > 24 ? raw.size() - 24 : 0;
    for (size_t i = from; i < raw.size(); ++i) bytes += hex2(static_cast<unsigned char>(raw[i])) + " ";
    if (shown != lastScreen) {
        lastScreen = shown;
        screenView->setPlainText(shown);
        screenView->moveCursor(QTextCursor::End);
    }
    screenBytes->setText(raw.empty() ? "Nothing printed yet. Use a Store to cell FF to print."
                                     : QString("%1 byte(s) printed · last bytes (hex): %2").arg(raw.size()).arg(bytes));

    // keep the PC visible even if it leaves the loaded program
    if (programLoaded) {
        const int pcEven = lastState.pc & ~1;
        if (pcEven < listStart || pcEven + 2 > listEnd) {
            listStart = std::min(listStart, pcEven);
            listEnd = std::min(256, std::max(listEnd, pcEven + 2));
            rebuildProgramTable();
        }
    }
    updateProgramRows();
    updateInspector();
    firstRefresh = false;
    paint();
    if (anyFlash && !fadeTimer.isActive()) fadeTimer.start(40);
}

void MainWindow::paint() {
    const int pc = lastState.pc;
    QSignalBlocker blk(memTable);
    for (int a = 0; a < 256; ++a) {
        QColor base = col::cell;
        if (a == 0xFF) base = col::cellScr;
        else if ((a == pc || a == pc + 1) && state != RunState::Halted) base = col::cellPC;
        else if (programLoaded && a >= loadAddr && a < progEnd) base = col::cellProg;
        auto* it = memTable->item(a >> 4, a & 15);
        it->setBackground(mix(base, col::flash, memFlash[a] * 0.9));
        it->setForeground(prevMem[a] == 0 && base == col::cell ? col::dim : col::text);
    }
    for (int i = 0; i < 16; ++i) {
        const QColor bg = mix(col::input, col::flash, regFlash[i] * 0.85);
        if (bg.rgb() == regCol[i]) continue;
        regCol[i] = bg.rgb();
        regEdit[i]->setStyleSheet(QString("QLineEdit{background:%1;border:1px solid %2;border-radius:6px;padding:2px;font-size:18px;font-weight:600;}"
                                          "QLineEdit:focus{border:1px solid #4dd0c8;}")
                                      .arg(bg.name(), regFlash[i] > 0 ? "#5bd778" : "#2d3340"));
    }
}

void MainWindow::fadeTick() {
    bool any = false;
    for (auto& f : memFlash) if (f > 0) { f = std::max(0.f, f - 0.07f); any = any || f > 0; }
    for (auto& f : regFlash) if (f > 0) { f = std::max(0.f, f - 0.07f); any = any || f > 0; }
    paint();
    if (!any) fadeTimer.stop();
}

// ============================================================ events
void MainWindow::closeEvent(QCloseEvent* e) {
    const auto answer = QMessageBox::question(this, "Exit simulator", "Do you want to exit the Vole simulator?",
                                              QMessageBox::Yes | QMessageBox::No, QMessageBox::No);
    if (answer == QMessageBox::Yes) e->accept();
    else e->ignore();
}

void MainWindow::dragEnterEvent(QDragEnterEvent* e) {
    if (e->mimeData()->hasUrls()) e->acceptProposedAction();
}

void MainWindow::dropEvent(QDropEvent* e) {
    for (const QUrl& u : e->mimeData()->urls())
        if (u.isLocalFile()) {
            QSignalBlocker b(examples);
            examples->setCurrentIndex(0);
            loadFile(u.toLocalFile(), parseAddr());
            break;
        }
}
