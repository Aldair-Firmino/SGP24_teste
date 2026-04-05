#include <QApplication>
#include <QWidget>
#include <QVBoxLayout>
#include <QTabWidget>
#include <QLineEdit>
#include <QPushButton>
#include <QPdfWriter>
#include <QPainter>
#include <QDateTime>

class SGP24 : public QWidget {
    Q_OBJECT

public:
    SGP24(QWidget *parent = nullptr) : QWidget(parent) {
        setWindowTitle("SGP-24 | Controle Operacional");
        resize(600, 800);

        // Layout Principal
        QVBoxLayout *mainLayout = new QVBoxLayout(this);
        QTabWidget *tabs = new QTabWidget();

        // Aba 1: Efetivo
        QWidget *abaEfetivo = new QWidget();
        QVBoxLayout *layoutEfetivo = new QVBoxLayout(abaEfetivo);
        chefeNome = new QLineEdit();
        chefeNome->setPlaceholderText("NOME DO CHEFE");
        layoutEfetivo->addWidget(chefeNome);
        
        // Adicionando campos para 10 policiais (simplificado)
        for(int i=0; i<10; ++i) {
            QLineEdit *p = new QLineEdit();
            p->setPlaceholderText(QString("Policial %1").arg(i+1));
            layoutEfetivo->addWidget(p);
            listaPoliciais.append(p);
        }

        tabs->addTab(abaEfetivo, "1. EFETIVO");

        // Botão Gerar PDF
        QPushButton *btnGerar = new QPushButton("GERAR CRONOGRAMA");
        connect(btnGerar, &QPushButton::clicked, this, &SGP24::gerarPDF);

        mainLayout->addWidget(tabs);
        mainLayout->addWidget(btnGerar);
    }

private slots:
    void gerarPDF() {
        QString fileName = "SGP24_Plantao.pdf";
        QPdfWriter writer(fileName);
        writer.setPageSize(QPageSize(QPageSize::A4));
        
        QPainter painter(&writer);
        painter.setFont(QFont("Arial", 14, QFont::Bold));
        painter.drawText(2000, 500, "SGP-24 | CRONOGRAMA DE PLANTAO");

        painter.setFont(QFont("Arial", 10));
        painter.drawText(500, 1500, "CHEFE: " + chefeNome->text().toUpper());

        // Rodapé (Marca d'água)
        painter.setPen(Qt::gray);
        painter.setFont(QFont("Arial", 8, QFont::StyleItalic));
        painter.drawText(6000, 13000, "Powered by Soluções Inteligentes");
        
        painter.end();
    }

private:
    QLineEdit *chefeNome;
    QList<QLineEdit*> listaPoliciais;
};

int main(int argc, char *argv[]) {
    QApplication a(argc, argv);
    SGP24 w;
    w.show();
    return a.exec();
}