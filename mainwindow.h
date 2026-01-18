#ifndef MAINWINDOW_H
#define MAINWINDOW_H

#include <QMainWindow>

namespace Ui {
class MainWindow;
}

class MainWindow : public QMainWindow
{
    Q_OBJECT

public:
    explicit MainWindow(QWidget *parent = nullptr);
    ~MainWindow();

private slots:
    void onSaveClicked();
    void onBacktestBClicked();
    void onStrategyClicked();
    void onOpenMainClicked();
    void onOpenSavedClicked();
    void openSavedStrategy(QStringList rowdata);
    void errorPopup(QString warning);

private:
    bool checkConfig();
    bool checkParams();
    void loadStrategies();
    void loadCsvFiles();
    void loadSavedResults();
    auto genConfig();
    auto genParams();
    Ui::MainWindow *ui;
};

#endif // MAINWINDOW_H
