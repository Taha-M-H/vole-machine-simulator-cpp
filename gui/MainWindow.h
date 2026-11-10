#ifndef MAINWINDOW_H
#define MAINWINDOW_H

#include <QMainWindow>
#include <QTimer>
#include <array>
#include "../Machine.h"
#include "../CPUState.h"

class QTableWidget;
class QTableWidgetItem;
class QLabel;
class QLineEdit;
class QPushButton;
class QComboBox;
class QSlider;
class QPlainTextEdit;
class QFrame;
class QStackedWidget;

class MainWindow : public QMainWindow {
    Q_OBJECT
public:
    explicit MainWindow(QWidget* parent = nullptr);

    // Public so they can also be driven from the command line / tests.
    bool openFile(const QString& path);
    void stepOnce();
    void toggleRun();

protected:
    void closeEvent(QCloseEvent* e) override;
    void dragEnterEvent(QDragEnterEvent* e) override;
    void dropEvent(QDropEvent* e) override;

private:
    enum class RunState { Empty, Ready, Running, Paused, Halted, Error };
    enum class Tone { Info, Good, Bad };

    // ---- building the window
    void buildMenus();
    QWidget* buildTopBar();
    QWidget* buildBanner();
    QWidget* buildProgramPane();
    QWidget* buildMemoryPane();
    QWidget* buildRightPane();
    void fillExamples();

    // ---- actions
    void openDialog();
    bool loadFile(const QString& path, int addr);
    int  parseAddr() const;
    void restart();
    void clearMachine();
    StepResult stepCore();
    void handleResult(StepResult r);
    void tick();
    void startRun();
    void pauseRun();
    void memoryEdited(QTableWidgetItem* it);
    void registerEdited(int i);
    void pcEdited();
    void showHelp();

    // ---- view
    void refresh();
    void paint();
    void fadeTick();
    void rebuildProgramTable();
    void updateProgramRows();
    void updateInspector();
    void setState(RunState s);
    void setBanner(Tone t, const QString& html, bool again = false, bool other = false, bool restartBtn = false);
    void setChip(int idx);
    void animatePipeline();
    int  speedIndex() const;

    // ---- model + bookkeeping
    Machine machine;
    CPUState lastState{};
    RunState state = RunState::Empty;
    bool programLoaded = false;
    QString lastFile;
    int loadAddr = 0, progEnd = 0, listStart = 0, listEnd = 2;
    bool firstRefresh = true, hasLast = false;
    int lastAddr = 0, lastIR = 0;
    std::array<int, 256> prevMem;
    std::array<int, 16> prevReg;
    std::array<float, 256> memFlash;
    std::array<float, 16> regFlash;
    std::array<bool, 256> visited;
    std::array<QRgb, 16> regCol;
    QString lastScreen;
    QTimer runTimer, fadeTimer;

    // ---- widgets
    QPushButton *openBtn, *stepBtn, *runBtn, *restartBtn;
    QPushButton *btnAgain, *btnOther, *btnRestart;
    QComboBox* examples;
    QLineEdit* addrEdit;
    QSlider* speed;
    QLabel *speedLbl, *badge, *bannerLabel;
    QFrame* banner;
    QStackedWidget* progStack;
    QTableWidget *progTable, *memTable;
    QLabel *inspTitle, *inspFields, *inspText, *inspLast;
    QLabel* chips[3];
    QLineEdit* pcEdit;
    QLabel* irLabel;
    QLineEdit* regEdit[16];
    QLabel* regDec[16];
    QPlainTextEdit* screenView;
    QLabel* screenBytes;
};

#endif
