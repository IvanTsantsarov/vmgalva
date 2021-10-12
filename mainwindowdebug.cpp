#include <QNetworkAccessManager>
#include <QFileSystemModel>
#include <QIODevice>
#include <QFile>
#include <QFileInfo>
#include "ui_mainwindow.h"

#include "mainwindow.h"
#include "line.h"
#include "ethernet.h"
#include "Controller/Arduino/commands.h"
#include "settings.h"
#include "os.h"
#include "netmanager.h"
#include "logger.h"

void MainWindow::setupDebugTab()
{
    QFileSystemModel* model = new QFileSystemModel();

    mOs = new OS;
    mOs->init();

    model->setReadOnly(true);

    QStringList filter;
    filter.append("*.conf");
    model->setNameFilters(filter);

    model->setRootPath(Settings::fullPath(""));
    ui->treeDebugConfigFiles->setModel(model);

    QModelIndex index = model->index(Settings::fullPath(""));
    ui->treeDebugConfigFiles->expand(index);
    ui->treeDebugConfigFiles->scrollTo(index);
    ui->treeDebugConfigFiles->setCurrentIndex(index);
    ui->treeDebugConfigFiles->resizeColumnToContents(0);

    for (int i = 1; i < model->columnCount(); ++i)
        ui->treeDebugConfigFiles->hideColumn(i);

    // fill resolutions combo
    for( int i = 0; i < SCREEN_RES_MAX; i ++)
    {
        ScreenRes& r= gScreenRes[i];
        ui->comboDebugResolution->addItem(QString("%1x%2").arg(r.x).arg(r.y));
    }

    // mNetManager = new NetManager(); // obsolete qt6
    refreshOnlineStatus();

    // TODO: implement hidden buttons after Qt 5.15
    // and show next tow buttons
    ui->btnWifiConnect->hide();
    ui->btnWifiRefresh->hide();
}

void MainWindow::on_btnWifiRefresh_clicked()
{
    // obsolete qt6
/*
    mNetManager->updateConfigurations();
    ui->listWifi->clear();
    ui->btnWifiRefresh->setText("Wait...");
*/
}

void MainWindow::on_listWifi_currentRowChanged(int currentRow)
{
    // obsolete qt6
/*
    QListWidgetItem* item =  ui->listWifi->item(currentRow);

    QNetworkSession::State state = QNetworkSession::State(item->data(Qt::UserRole).toInt());

    if(  nullptr != item || QNetworkSession::NotAvailable == state || QNetworkSession::Invalid == state ) {
        ui->btnWifiConnect->setEnabled(false);
        return;
    }

    if( QNetworkSession::Connected == state ) {
        ui->btnWifiConnect->setText("Disconnect");
    }else {
        ui->btnWifiConnect->setText("Connect");
    }
*/
}

void MainWindow::on_checkWifiConnect_clicked()
{
    // obsolete qt6
/*
    if( !ui->btnWifiConnect->isEnabled() ) {
        return;
    }

    QListWidgetItem* item = ui->listWifi->currentItem();
    if( nullptr == item ) {
        return;
    }

    QNetworkSession::State state = QNetworkSession::State(item->data(Qt::UserRole).toInt());

    if( QNetworkSession::Connected == state) {

        QNetworkConfiguration cfg = mNetManager->configFromNetworkName(item->text());

        if( !cfg.isValid() ) {
            gLog.warning(QString("Newtork configuration not valid for %1!").arg(cfg.name()));
            return;
        }

        QNetworkSession s(cfg);

        if( !s.isOpen()) {
            s.close();
        }else {
            if( QNetworkSession::Disconnected == state ) {
                s.open();
            }
        }
        return;
    }
*/
}


void MainWindow::onWifiScanFinished()
{
    refillWifiList();
    ui->btnWifiRefresh->setText("Refresh");
}

void MainWindow::onlineStateChanged(bool isOnline)
{
    Q_UNUSED(isOnline);
    refreshOnlineStatus();
}


void MainWindow::refillWifiList()
{
    // obsolete qt6
/*
    ui->listWifi->clear();
    QList<QNetworkConfiguration> netList = mNetManager->allConfigurations();

    QIcon iconConnected = QIcon(":/res/okwork.png");
    QIcon iconNo = QIcon(":/res/minus.png");
    QIcon iconOk = QIcon(":/res/ok.png");

    foreach(QNetworkConfiguration cfg, netList)
    {
        QString id = cfg.identifier();

        if (id.indexOf("NetworkManager") >= 0 )
        {
            QString name = cfg.name();
            if( name == "" ) {
                name = "<Unknown>";
            }

            QNetworkSession s(cfg);
            QIcon icon;

            switch(s.state()) {
                case QNetworkSession::Connected:
                    icon = iconConnected;
                    break;
                case QNetworkSession::Invalid:
                case QNetworkSession::NotAvailable:
                    icon = iconNo;
                    break;
                default: icon = iconOk;
            }

            QListWidgetItem* item = new QListWidgetItem(icon, cfg.name());
            item->setData(Qt::UserRole, s.state());
            ui->listWifi->addItem( item );
        }
    }

    refreshOnlineStatus();
*/
}

void MainWindow::refreshOnlineStatus()
{
    // qt6
    // ui->labelOnlineStatus->setText(mNetManager->isOnline() ? "Online" : "Offline");
}

void MainWindow::on_btnDebugControllerFreeMem_clicked()
{
    mLine->eth()->sendCmd(Cmd::MemFree, 0);
}


void MainWindow::on_btnDebugControllerReconect_clicked()
{
    mLine->eth()->close();
    mIsConnected = false;
}

void MainWindow::on_btnDebugControllerRestart_clicked()
{
    mLine->eth()->sendCmd(Cmd::Restart, 0);
}

void MainWindow::on_btnDebugControllerReconRest_clicked()
{
    mLine->eth()->sendCmd(Cmd::Restart, 0);
    mLine->eth()->close();
    mIsConnected = false;
}

void MainWindow::on_treeDebugConfigFiles_activated(const QModelIndex &index)
{
    QFileSystemModel* model = (QFileSystemModel*)ui->treeDebugConfigFiles->model();
    QFileInfo fi = model->fileInfo(index);
    if( fi.suffix() != "conf")
        return;

    QFile f(fi.absoluteFilePath());
    f.open(QIODevice::ReadOnly);
    ui->editDebugConfig->setPlainText( QString::fromLatin1(f.readAll()) );
    ui->groupDebugConfigFiles->setTitle(fi.fileName());

}

void MainWindow::on_btnDebugConfigSave_clicked()
{
    QFileSystemModel* model = (QFileSystemModel*)ui->treeDebugConfigFiles->model();
    QModelIndex index = ui->treeDebugConfigFiles->currentIndex();
    if( !index.isValid() )
    {
        msgError( QString("Config file not selected!") );
        return;
    }

    QFileInfo fi = model->fileInfo(index);

    QFile f(fi.absoluteFilePath());
    f.open(QIODevice::WriteOnly);
    QByteArray ba = ui->editDebugConfig->toPlainText().toLatin1();
    if( ba.count() == f.write(ba) )
        msgInfo( QString("%1 saved!").arg(fi.fileName()));
    else
        msgError( QString("%1 saving!").arg(fi.fileName()));

}


void MainWindow::on_editTerminalCmd_returnPressed()
{
    QString out, str = ui->editTerminalCmd->text();
    ui->editTerminalCmd->clear();

    if( str == "exit") {
        mIsClosePermitted = true;
        close();
        return;
    }

    mOs->runShellCmd(str, ui->checkDebugTerminalRoot->isChecked(), &out);

    ui->editTerminal->append(">");
    ui->editTerminal->append(str);
    ui->editTerminal->append("\n");
    ui->editTerminal->append("<");
    ui->editTerminal->append(out);
    ui->editTerminal->append("\n");
}

void MainWindow::on_btnTerminalClear_clicked()
{
    ui->editTerminal->clear();
}

void MainWindow::on_comboDebugResolution_currentIndexChanged(int index)
{
//    if( !mIsLoaded )
//        return;

    setupWindowSize(index);
}

void MainWindow::on_btnDebugUpdate_clicked()
{
    QString updateScript;
    QString scriptParams;

#ifdef Q_OS_LINUX
    updateScript = "./update.sh";
    scriptParams = gOS.rootPassword();
#elif defined Q_OS_WINDOWS
    updateScript = "./update.bat";
#endif

    QFile updateScriptFile(updateScript);
    if( updateScriptFile.exists() ) {
        gOS.runShellCmd( QString("%1 %2 %3").arg("x-terminal-emulator -e").arg(updateScript).arg(scriptParams) );
    } else {
        msgError(QString("Update script \"%1\" doesn't exists!").arg(updateScript));
    }
}
