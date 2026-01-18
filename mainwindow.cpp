#include "mainwindow.h"
#include "ui_mainwindow.h"

#include "backtestEngine.h"
#include "configBuilder.h"
#include "strategy_types.h"

#include <QDir>
#include <QFileInfoList>
#include <QMessageBox>
#include <iostream>
#include <chrono>
#include <ctime>

backtestEngine engine;

MainWindow::MainWindow(QWidget *parent)
    : QMainWindow(parent)
    , ui(new Ui::MainWindow)
{
    ui->setupUi(this);

    QIntValidator *intValidator = new QIntValidator(0, 2147483647, this);
    ui->InitialCLE->setValidator(intValidator);

    QIntValidator *slipcom = new QIntValidator(0, 10000, this);
    ui->commisionLE->setValidator(slipcom);
    ui->slippageLE->setValidator(slipcom);

    QDoubleValidator *doubleValidator = new QDoubleValidator(0.0, 100.0, 2, this); // Range and decimal places
    ui->SPARAM1LE->setValidator(doubleValidator);
    ui->SPARAM2LE->setValidator(doubleValidator);
    ui->SPARAM3LE->setValidator(doubleValidator);
    ui->SPARAM4LE->setValidator(doubleValidator);
    ui->SPARAM5LE->setValidator(doubleValidator);


    loadCsvFiles();
    loadStrategies();

    connect(ui->SaveResultsB, &QPushButton::clicked,
            this, &MainWindow::onSaveClicked);
    connect(ui->runBacktestB, &QPushButton::clicked,
            this, &MainWindow::onBacktestBClicked);
    connect(ui->strategyListWidget, &QListWidget::itemPressed,
            this, &MainWindow::onStrategyClicked);
    connect(ui->openMain, &QAction::triggered, this, &MainWindow::onOpenMainClicked);
    connect(ui->openSaved, &QAction::triggered, this, &MainWindow::onOpenSavedClicked);
    connect(ui->tableWidget, &QTableWidget::cellDoubleClicked,
            this, [&](int row, int col) {
                int columnCount = ui->tableWidget->columnCount();
                QStringList rowdata;

                for (int col{}; col < columnCount - 1; col++){
                    QTableWidgetItem *item = ui->tableWidget->item(row, col);
                    rowdata << item->text();
                }
                MainWindow::openSavedStrategy(rowdata);
            });

}

MainWindow::~MainWindow()
{
    delete ui;
}

void MainWindow::loadCsvFiles(){
    // Folder where CSVs are stored
    QString folderPath = "../../backtestData";

    QDir dir(folderPath);

    QStringList filters;
    filters << "*.csv";

    // Get list of CSV files
    QFileInfoList list = dir.entryInfoList(filters, QDir::Files);

    ui->listWidget->clear();

    // Add names to the list widget
    for (const QFileInfo &file : list) {
        ui->listWidget->addItem(file.baseName());
    }
    ui->listWidget->setSelectionMode(QAbstractItemView::ExtendedSelection);
}

void MainWindow::loadStrategies(){

    for (size_t var = 0; var < STRATEGY_TYPE_COUNT; ++var) {
        StrategyType type = ALL_STRATEGY_TYPES[var];
        std::string name(strategyName(type));
        QString stratName = QString::fromStdString(name);
        ui->strategyListWidget->addItem(stratName);
    }
}

void MainWindow::openSavedStrategy(QStringList rowdata){
    ui->stackedWidget->setCurrentIndex(0);

    QList<QListWidgetItem*> foundItems = ui->strategyListWidget->findItems(rowdata[0], Qt::MatchFixedString);
    if (!foundItems.isEmpty()) {
        ui->strategyListWidget->setCurrentItem(foundItems.first());
    }

    ui->SPARAM1LE->setText(rowdata[1]);
    ui->SPARAM2LE->setText(rowdata[2]);
    ui->SPARAM3LE->setText(rowdata[3]);

    ui->ICOUT->setText(rowdata[4]);
    ui->TPVOUT->setText(rowdata[5]);
    ui->TROUT->setText(rowdata[6]);

    ui->InitialCLE->setText(rowdata[4]);
    QDate startdate = QDate::fromString(rowdata[7], "yyyy-MM-dd");
    ui->StartDEdit->setDate(startdate);
    QDate enddate = QDate::fromString(rowdata[8], "yyyy-MM-dd");
    ui->EndDEdit->setDate(enddate);
    ui->commisionLE->setText(rowdata[9]);
    ui->slippageLE->setText(rowdata[10]);

}

auto MainWindow::genParams() {
    QList<QListWidgetItem*> selectedStrat = ui->strategyListWidget->selectedItems();
    StrategyType type;
    for (QListWidgetItem *item : std::as_const(selectedStrat))
    {
        QString strategy = item->text();
        type = getStratFromString(strategy.toStdString());
    }

    double param1;
    double param2;
    double param3;
    // double param4;
    // double param5;

    std::vector<double> results;

    if (type == StrategyType::BollingerBands){
        param1 = ui->SPARAM1LE->text().toInt();
        param2 = ui->SPARAM2LE->text().toDouble();
        auto params = StrategyParams::bollingerBands(param1, param2);
        return params;

    }
    else if (type == StrategyType::SMACrossover){
        param1 = ui->SPARAM1LE->text().toInt();
        param2 = ui->SPARAM2LE->text().toInt();
        param3 = ui->SPARAM3LE->text().toInt();
        auto params = StrategyParams::smaCrossover(param1, param2, param3);
        return params;

    }
    else {
        throw std::invalid_argument("No Strategy Selected");
    }
}

auto MainWindow::genConfig(){
    QString com = ui->commisionLE->text();
    QString slip = ui->slippageLE->text();
    QString iCapital = ui->InitialCLE->text();
    QString sDate = ui->StartDEdit->text();
    QString eDate = ui->EndDEdit->text();

    QList<QListWidgetItem*> selected = ui->listWidget->selectedItems();
    std::vector<std::string> symbols;

    for (QListWidgetItem *item : std::as_const(selected))
    {
        QString filename = item->text();
        symbols.push_back(filename.toStdString());
    }


    double comission = com.toDouble();
    double slippage = slip.toDouble();
    double initialCapital = iCapital.toDouble();
    if (initialCapital == 0){
        initialCapital = 10000;
    }
    std::string startDate = sDate.toStdString();
    std::string endDate = eDate.toStdString();

    backtestConfig config = configBuilder()
        .setInitialCapital(initialCapital)
        .setStartTime(startDate)
        .setEndTime(endDate)
        .setCommision(comission)
        .setSlippage(slippage)
        .setSymbols(symbols)
        .setSizingPercent(0.10)
        .build();


    return config;
}

void MainWindow::onBacktestBClicked(){
    // check if config is valid,, visually
    // check if params are valid
    bool valid = checkConfig();

    if (valid != 0){
        valid = checkParams();
    }

    if (valid == 1){
        auto config = genConfig();

        std::vector<double> results;

        auto params = genParams();

        results = engine.runBacktest(params, config);


        QString icout = QString::number(results[0]);
        QString ecout = QString::number(results[1]);
        QString pvout = QString::number(results[2]);
        QString tpvout = QString::number(results[3]);
        QString trout = QString::number(results[4]);
        ui->ICOUT->setText(icout);
        ui->ECOUT->setText(ecout);
        ui->PVOUT->setText(pvout);
        ui->TPVOUT->setText(tpvout);
        ui->TROUT->setText(trout);
    }
}

bool MainWindow::checkConfig(){
    double ic = ui->InitialCLE->text().toDouble();
    QDate sdate = ui->StartDEdit->date();
    QDate edate = ui->EndDEdit->date();

    if (sdate > edate){
        errorPopup("Start date must be before end date");
        return 0;
    }
    QList<QListWidgetItem*> selected = ui->listWidget->selectedItems();
    if (selected.empty()){
        errorPopup("You must select at least one symbol");
        return 0;
    }

    return 1;
}


bool MainWindow::checkParams(){
    QList<QListWidgetItem*> selected = ui->strategyListWidget->selectedItems();
    if (selected.empty()){
        errorPopup("You must select a backtest strategy");
        return 0;
    }
    return 1;
}

void MainWindow::errorPopup(QString warning){
    QMessageBox::warning(
        this,                   // parent = MainWindow
        "Error",                // title
        warning // message
        );
}


void MainWindow::onSaveClicked(){
    //results
    const auto now = std::chrono::system_clock::now();

    std::time_t t = std::chrono::system_clock::to_time_t(now);

    std::tm tm = *std::localtime(&t);

    std::ostringstream oss;

    oss << std::put_time(&tm, "%Y%m%d%H%M%S");

    engine.saveResults(oss.str(), genParams());
}

void MainWindow::onOpenMainClicked(){
    ui->stackedWidget->setCurrentIndex(0);
}

void MainWindow::onOpenSavedClicked(){
    loadSavedResults();
    ui->stackedWidget->setCurrentIndex(1);
}

void MainWindow::onStrategyClicked(){
    QList<QListWidgetItem*> selected = ui->strategyListWidget->selectedItems();
    StrategyType type;
    for (QListWidgetItem *item : std::as_const(selected))
    {
        QString strategy = item->text();
        type = getStratFromString(strategy.toStdString());
    }
    std::vector<ParameterInfo> params = getParams(type);
    size_t var = -1;
    ui->SPARAM1LE->clear();
    ui->SPARAM2LE->clear();
    ui->SPARAM3LE->clear();
    ui->SPARAM4LE->clear();
    ui->SPARAM5LE->clear();

    for (const auto& param : params) {
        switch (++var) {
        case 0:
            ui->SP1LABEL->setText(QString::fromStdString(param.name));
            ui->SPARAM1LE->setReadOnly(false);
            ui->SPARAM1LE->setPlaceholderText(QString::fromStdString(param.defaultValue));
            continue;
        case 1:
            ui->SP2LABEL->setText(QString::fromStdString(param.name));
            ui->SPARAM2LE->setReadOnly(false);
            ui->SPARAM2LE->setPlaceholderText(QString::fromStdString(param.defaultValue));
            continue;
        case 2:
            ui->SP3LABEL->setText(QString::fromStdString(param.name));
            ui->SPARAM3LE->setReadOnly(false);        
            ui->SPARAM3LE->setPlaceholderText(QString::fromStdString(param.defaultValue));
            continue;
        case 3:
            ui->SP4LABEL->setText(QString::fromStdString(param.name));
            ui->SPARAM4LE->setReadOnly(false);
            ui->SPARAM4LE->setPlaceholderText(QString::fromStdString(param.defaultValue));
            continue;
        case 4:
            ui->SP5LABEL->setText(QString::fromStdString(param.name));
            ui->SPARAM5LE->setReadOnly(false);
            ui->SPARAM5LE->setPlaceholderText(QString::fromStdString(param.defaultValue));
            continue;
        default:
            break;
        }
    }
    var++;
    for (;var < 5; ++var){
        switch (var) {
        case 0:
            ui->SP1LABEL->setText("Param 1");
            ui->SPARAM1LE->setReadOnly(true);
            ui->SPARAM1LE->setPlaceholderText("-");
            continue;
        case 1:
            ui->SP2LABEL->setText("Param 2");
            ui->SPARAM2LE->setReadOnly(true);
            ui->SPARAM2LE->setPlaceholderText("-");
            continue;
        case 2:
            ui->SP3LABEL->setText("Param 3");
            ui->SPARAM3LE->setReadOnly(true);
            ui->SPARAM3LE->setPlaceholderText("-");
            continue;
        case 3:
            ui->SP4LABEL->setText("Param 4");
            ui->SPARAM4LE->setReadOnly(true);
            ui->SPARAM4LE->setPlaceholderText("-");
            continue;
        case 4:
            ui->SP5LABEL->setText("Param 5");
            ui->SPARAM5LE->setReadOnly(true);
            ui->SPARAM5LE->setPlaceholderText("-");
            continue;
        default:
            break;
        }
    }
}

QStringList readCsvLine(const QString &path)
{
    QFile file(path);
    if (!file.open(QIODevice::ReadOnly | QIODevice::Text))
        return {};

    QTextStream in(&file);

    in.readLine(); //skip first line

    QString line = in.readLine();   // read second line only (summary row)
    return line.split(",");
}

void MainWindow::loadSavedResults(){
    // Folder where CSVs are stored
    QString folderPath = "../../savedResults";

    QDir dir(folderPath);

    QStringList filters;
    filters << "*.csv";

    // Get list of CSV files
    QFileInfoList files = dir.entryInfoList(filters, QDir::Files);

    ui->tableWidget->clear();

    ui->tableWidget->setRowCount(files.size());

    int row = 0;
    for (const QFileInfo &info : files)
    {
        QStringList values = readCsvLine(info.absoluteFilePath());

        if (row == 0)
            ui->tableWidget->setColumnCount(values.size());
        for (int col = 0; col < values.size(); col++)
        {
            ui->tableWidget->setItem(row, col,
                                     new QTableWidgetItem(values[col]));
        }

        row++;
    }
    QStringList headers = {"Strategy Type","Param 1","Param 2","Param 3","Initial Capital","Final Value","Return %","Start Date","End Date","Slippage","Commision"};
    ui->tableWidget->setHorizontalHeaderLabels(headers);
    ui->tableWidget->setSortingEnabled(true);
    ui->tableWidget->setSelectionBehavior(QAbstractItemView::SelectRows);
    ui->tableWidget->setEditTriggers(QAbstractItemView::NoEditTriggers);

}


