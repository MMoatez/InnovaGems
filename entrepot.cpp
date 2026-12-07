#include "entrepot.h"
#include <QSqlQuery>
#include <QIODevice>
#include <QFile>
#include <QTextStream>
#include <QDateTime>
#include <QDebug>
#include <QSqlQueryModel>
#include <QSqlRecord>
#include <QPrinter>
#include <QTextDocument>
#include <QTextCursor>


Entrepot::Entrepot()
{

}
Entrepot::Entrepot(int ID_ARTICLE,QString nomArticle,int QuantiteArticle,QString DateEnrg)
{

    this->ID_ARTICLE= ID_ARTICLE;
    this->nomArticle = nomArticle;
    this->QuantiteArticle = QuantiteArticle;
    this->DateEnrg= DateEnrg;

}
bool Entrepot::ajouterEntrepot()
{
QSqlQuery query;

    query.prepare("INSERT INTO ARTICLE (ID_ARTICLE,nomArticle,QuantiteArticle,DateEnrg) "
                        "VALUES (:ID_ARTICLE, :nomArticle, :QuantiteArticle,:DateEnrg)");
    query.bindValue(":ID_ARTICLE",ID_ARTICLE);
    query.bindValue(":nomArticle",nomArticle);
    query.bindValue(":QuantiteArticle",QuantiteArticle);
    query.bindValue(":DateEnrg",DateEnrg);


    saveHistorique("Ajout de l'entrepôt ID " + QString::number(ID_ARTICLE) + " - " + nomArticle);

    return    query.exec();

}

QSqlQueryModel* Entrepot::AfficherEntrepot()
{
    QSqlQuery query;

    QSqlQueryModel* model = new QSqlQueryModel();

    model->setQuery("Select * from ARTICLE");


    return  model;
}
bool Entrepot::ModifierEntrepot(int ID_ARTICLE,QString nomArticle, int QuantiteArticle,QString DateEnrg)
{

    QSqlQuery query;
    query.prepare("UPDATE ARTICLE SET nomArticle= :nomArticle, QuantiteArticle= :QuantiteArticle, DateEnrg= :DateEnrg where ID_ARTICLE= :ID_ARTICLE ");
    query.bindValue(":ID_ARTICLE", ID_ARTICLE);
    query.bindValue(":nomArticle", nomArticle);
    query.bindValue(":QuantiteArticle",QuantiteArticle);
    query.bindValue(":DateEnrg",DateEnrg);
    saveHistorique("Modification de l'entrepôt ID " + QString::number(ID_ARTICLE) + " - " + nomArticle);

            return    query.exec();

}
bool Entrepot::SupprimerEntrepot(int ID_ARTICLE)
{
    QSqlQuery query;

    query.prepare("Delete FROM ARTICLE WHERE ID_ARTICLE = :ID_ARTICLE");

    query.bindValue(":ID_ARTICLE",ID_ARTICLE);
    saveHistorique("Supprition de l'entrepôt ID " + QString::number(ID_ARTICLE) + " - " + nomArticle +"---" +DateEnrg);

    return query.exec();
}
QSqlQueryModel * Entrepot ::afficheroncomboDEnt()
{

    QSqlQueryModel * model= new QSqlQueryModel();

    model->setQuery("select * from ARTICLE");
    model->setHeaderData(0, Qt::Horizontal, QObject::tr("ID_ARTICLE"));

        return model;
}
QSqlQueryModel * Entrepot::NombreLignesEntrepot()
{
     QSqlQueryModel * model= new QSqlQueryModel();
     model->setQuery("SELECT COUNT(*) AS Nbr_Articles FROM ARTICLE");

 return model;
}


void Entrepot::saveHistorique(const QString &action) {
    QFile file("histo_entrepot.txt");
    if (file.open(QIODevice::Append | QIODevice::Text)) {
        QTextStream out(&file);
        out << QDateTime::currentDateTime().toString("yyyy-MM-dd HH:mm:ss") << " - " << action << "\n";
        file.close();
    } else {
        // Gérer l'erreur d'ouverture du fichier si nécessaire
        qDebug() << "Erreur : Impossible d'ouvrir le fichier d'historique";
    }
}

QStandardItemModel* Entrepot::lireHistoriqueEtRetournerModele() {
    QStandardItemModel *model = new QStandardItemModel();

    QFile file("histo_entrepot.txt");
    if (file.open(QIODevice::ReadOnly | QIODevice::Text)) {
        QTextStream in(&file);
        model->setHorizontalHeaderLabels(QStringList() << "Description" );

        int row = 0;
        while (!in.atEnd()) {
            QString line = in.readLine();
            QList<QStandardItem*> items;
            items.append(new QStandardItem(line));
            model->insertRow(row, items);
            ++row;
        }
        file.close();
    } else {
        qDebug() << "Erreur : Impossible d'ouvrir le fichier d'historique";
    }

    return model;
}
void Entrepot::updateProgressBar(QProgressBar *progressBar) {
    int maxCapacity = 50;
    progressBar->setMaximum(maxCapacity);

    // Définir la couleur par défaut (par exemple, vert)
    progressBar->setStyleSheet("QProgressBar::chunk { background-color: green; }");

    int totalQuantity = 0;
    QSqlQuery query("SELECT SUM(QuantiteArticle) as TotalQuantity FROM ARTICLE");
    if (query.next()) {
        totalQuantity = query.value(0).toInt();
    }

    // Mettre à jour la valeur de la barre de progression
    progressBar->setValue(totalQuantity);

    // Changer la couleur en rouge si la valeur est de 30 ou plus
    if (totalQuantity >= 40) {
        progressBar->setStyleSheet("QProgressBar::chunk { background-color: red; }");
    }
}

QChartView* Entrepot::performStatisticalAnalysis(const QString& criteria)
{
    QBarSeries* series = new QBarSeries();
    QSqlQueryModel* model = new QSqlQueryModel();

    // Assuming 'criteria' is the column name you want to use for statistical analysis
    QString queryStr = "SELECT " + criteria + ", COUNT(*) AS Count FROM ARTICLE GROUP BY " + criteria;
    model->setQuery(queryStr);

    for (int i = 0; i < model->rowCount(); ++i) {
        QString value = model->record(i).value(criteria).toString();
        int count = model->record(i).value("Count").toInt();

        QBarSet* set = new QBarSet(value);
        *set << count;
        series->append(set);
    }

    QChart* chart = new QChart();
    chart->addSeries(series);
    chart->setTitle("Statistical Analysis based on " + criteria);
    chart->setAnimationOptions(QChart::SeriesAnimations);

    chart->createDefaultAxes();
    chart->axes(Qt::Horizontal).first()->setTitleText(criteria);
    chart->axes(Qt::Vertical).first()->setTitleText("Count");

    QChartView* chartView = new QChartView(chart);
    chartView->setRenderHint(QPainter::Antialiasing);

    return chartView;
}

void Entrepot::genererPDF()
{
    QSqlQueryModel *model = new QSqlQueryModel();
    model->setQuery("select * from ARTICLE");

    QString directoryPath = "C:/Users/hedia/OneDrive/Bureau";

    QDir dir(directoryPath);
    if (!dir.exists()) {
        dir.mkpath(".");
    }

    QString filePath = QDir(directoryPath).filePath("entrepot_articles.pdf");

    QPrinter printer;
    printer.setOutputFormat(QPrinter::PdfFormat);
    printer.setOutputFileName(filePath);
    printer.setPaperSize(QPrinter::A4);
    printer.setFullPage(true);
    printer.setResolution(300);

    // Prepare the HTML content
    QString htmlContent;
    htmlContent.append("<html><body>");
    htmlContent.append("<h1>List of Articles</h1>");
    htmlContent.append("<table border='1' cellspacing='0' cellpadding='4'>");

    htmlContent.append("<tr>");
    for (int i = 0; i < model->columnCount(); ++i) {
        htmlContent.append("<th>").append(model->headerData(i, Qt::Horizontal).toString()).append("</th>");
    }
    htmlContent.append("</tr>");

    for (int row = 0; row < model->rowCount(); ++row) {
        htmlContent.append("<tr>");
        for (int col = 0; col < model->columnCount(); ++col) {
            htmlContent.append("<td>").append(model->record(row).value(col).toString()).append("</td>");
        }
        htmlContent.append("</tr>");
    }
    htmlContent.append("</table>");
    htmlContent.append("</body></html>");


    QTextDocument document;
    document.setHtml(htmlContent);

    document.print(&printer);
}

QSqlQueryModel  * Entrepot::trier(const QString &critere,const QString &order)
{
    QSqlQueryModel *model = new QSqlQueryModel();

     // Form the SQL query string with the ORDER BY clause using the criteria and order
     QString queryString = QString("SELECT * FROM ARTICLE ORDER BY %1 %2")
                           .arg(critere, order);

     model->setQuery(queryString);

     return model;
}







