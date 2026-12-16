#include <QApplication>

#include "janela_biblioteca.hpp"

int main(int argc, char* argv[]) {
    QApplication app(argc, argv);

    JanelaBiblioteca janela;  
    janela.show();

    return app.exec();
}
