#ifndef BIBLIOTECA_JANELA_BIBLIOTECA_HPP
#define BIBLIOTECA_JANELA_BIBLIOTECA_HPP

#include <QWidget>

#include <string_view>

#include "biblioteca/balcao.hpp"
#include "biblioteca/painel.hpp"

class QLabel;
class QLineEdit;
class QListWidget;
class QPushButton;

/* C4 - heranca multipla: QWidget para ser janela, PainelDoAcervo para cumprir o
mesmo contrato de dominio que o terminal cumpre. A base que vem do QObject
e a PRIMEIRA: o codigo gerado pelo moc presume isso*/
class JanelaBiblioteca final : public QWidget, public PainelDoAcervo {
    Q_OBJECT

public:
    explicit JanelaBiblioteca(QWidget* pai = nullptr);

    // PainelDoAcervo: como a janela relata o estado do acervo
    void mostrar_acervo(const Acervo& acervo) override;
    void relatar_aceite(const ItemAcervo& item) override;
    void relatar_recusa(std::string_view registro, MotivoRecusa motivo) override;

private slots:
    void catalogar();            
    void catalogar_ou_lancar();  
    void exigir_posicao();       

private:
    // o nucleo, por valor: a janela e dona do balcao, o balcao e dono dos itens
    BalcaoDeCatalogacao balcao_;

    // os widgets: criados com new, com pai; a arvore de objetos do Qt os destroi
    QLineEdit* campo_registro_;
    QPushButton* botao_catalogar_;
    QPushButton* botao_lancar_;
    QListWidget* lista_;
    QLineEdit* campo_posicao_;
    QPushButton* botao_posicao_;
    QLabel* status_;
};

#endif
