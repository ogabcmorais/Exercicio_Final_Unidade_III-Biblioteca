#include "janela_biblioteca.hpp"

#include <QHBoxLayout>
#include <QLabel>
#include <QLineEdit>
#include <QListWidget>
#include <QMessageBox>
#include <QPushButton>
#include <QString>
#include <QVBoxLayout>

#include <cstddef>
#include <string>

#include "biblioteca/catalogacao.hpp"
#include "biblioteca/erros.hpp"

namespace {
QString para_qt(std::string_view texto) {
    return QString::fromUtf8(texto.data(), static_cast<qsizetype>(texto.size()));
}

std::string do_qt(const QString& texto) { return texto.trimmed().toStdString(); }
}  // namespace

JanelaBiblioteca::JanelaBiblioteca(QWidget* pai)
    : QWidget(pai),
      balcao_("Balcao da Janela"),
      campo_registro_(new QLineEdit(this)),
      botao_catalogar_(new QPushButton("Catalogar", this)),
      botao_lancar_(new QPushButton("Catalogar ou lancar", this)),
      lista_(new QListWidget(this)),
      campo_posicao_(new QLineEdit(this)),
      botao_posicao_(new QPushButton("Exigir posicao", this)),
      status_(new QLabel(this)) {
    setWindowTitle("Biblioteca - catalogacao (Qt)");

    campo_registro_->setPlaceholderText(
        "livro;titulo;ano;autor  |  revista;titulo;ano;edicao  |  "
        "tese;titulo;ano;autor;orientador");
    campo_posicao_->setPlaceholderText("posicao (0, 1, 2...)");
    status_->setWordWrap(true);

    // B2 - leiaute: uma coluna (QVBoxLayout) com duas linhas (QHBoxLayout) aninhadas.
    // Os layouts reparentam os widgets para a janela; nada tem coordenada fixa.
    auto* linha_registro = new QHBoxLayout;
    linha_registro->addWidget(campo_registro_, 1);
    linha_registro->addWidget(botao_catalogar_);
    linha_registro->addWidget(botao_lancar_);

    auto* linha_posicao = new QHBoxLayout;
    linha_posicao->addWidget(campo_posicao_, 1);
    linha_posicao->addWidget(botao_posicao_);

    auto* coluna = new QVBoxLayout(this);  
    coluna->addLayout(linha_registro);     
    coluna->addWidget(lista_, 1);
    coluna->addLayout(linha_posicao);
    coluna->addWidget(status_);

    // B4 - ligacoes na forma moderna, com ponteiro-para-membro.
    connect(botao_catalogar_, &QPushButton::clicked, this, &JanelaBiblioteca::catalogar);
    connect(campo_registro_, &QLineEdit::returnPressed, this, &JanelaBiblioteca::catalogar);
    connect(botao_lancar_, &QPushButton::clicked, this,
            &JanelaBiblioteca::catalogar_ou_lancar);
    connect(botao_posicao_, &QPushButton::clicked, this, &JanelaBiblioteca::exigir_posicao);
    connect(campo_posicao_, &QLineEdit::returnPressed, this,
            &JanelaBiblioteca::exigir_posicao);

    
    for (const std::string_view registro : registros_iniciais()) {
        balcao_.catalogar(registro, *this);
    }
    status_->setText("Pronto. Digite um registro e clique em Catalogar.");
    resize(760, 420);
}

/* C1 - a lista e um reflexo do AcervoDe<ItemAcervo>: e refeita a partir dele a
cada mudanca, e nao guarda dado proprio. Os QListWidgetItem pertencem a lista;
os itens do acervo continuam pertencendo ao acervo.*/
void JanelaBiblioteca::mostrar_acervo(const Acervo& acervo) {
    lista_->clear();
    for (const auto& item : acervo) {
        lista_->addItem(para_qt(item->ficha()));
    }
}

void JanelaBiblioteca::relatar_aceite(const ItemAcervo& item) {
    status_->setText("Catalogado: " + para_qt(item.getTitulo()));
}

/* C2 - a recusa do variant vira texto no QLabel de status. O texto vem de
descrever(), do nucleo: a mesma funcao que o terminal imprime*/
void JanelaBiblioteca::relatar_recusa(std::string_view registro, MotivoRecusa motivo) {
    status_->setText("Recusado (" + para_qt(descrever(motivo)) + "): \"" +
                     para_qt(registro) + "\"");
}

void JanelaBiblioteca::catalogar() {
    if (balcao_.catalogar(do_qt(campo_registro_->text()), *this)) {
        campo_registro_->clear();
        lista_->setCurrentRow(lista_->count() - 1);
    }
}

// C3 - a excecao vira QMessageBox: o what() e o dado estruturado da folha.
void JanelaBiblioteca::catalogar_ou_lancar() {
    try {
        balcao_.catalogar_ou_lancar(do_qt(campo_registro_->text()), *this);
        campo_registro_->clear();
        lista_->setCurrentRow(lista_->count() - 1);
    } catch (const RegistroInvalido& e) {
        status_->setText("RegistroInvalido: o acervo nao mudou.");
        QMessageBox::warning(this, "Registro invalido",
                             para_qt(e.what()) + "\n\nmotivo: " +
                                 para_qt(descrever(e.motivo())));
    }
}

void JanelaBiblioteca::exigir_posicao() {
    bool eh_numero = false;
    const qulonglong digitada = campo_posicao_->text().trimmed().toULongLong(&eh_numero);
    if (!eh_numero) {
        QMessageBox::warning(this, "Posicao invalida",
                             "A posicao precisa ser um numero inteiro nao negativo.");
        return;
    }
    const auto posicao = static_cast<std::size_t>(digitada);
    try {
        const ItemAcervo& item = balcao_.exigir(posicao);
        lista_->setCurrentRow(static_cast<int>(posicao));
        status_->setText("Posicao " + QString::number(digitada) + ": " +
                         para_qt(item.ficha()));
    } catch (const ItemInacessivel& e) {
        status_->setText("ItemInacessivel: nada foi selecionado.");
        QMessageBox::critical(this, "Item inacessivel",
                              para_qt(e.what()) + "\n\nposicao pedida: " +
                                  QString::number(e.posicao()) +
                                  "\ntotal no acervo: " + QString::number(e.total()));
    }
}
