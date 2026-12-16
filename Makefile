BUILD := build
BUILD_SEM_GUI := build-sem-gui
TERMINAL := $(BUILD)/biblioteca_terminal
GUI := $(BUILD)/biblioteca_gui

.PHONY: all sem_gui roda janela verifica limpa

all:
	cmake -S . -B $(BUILD) -DBIBLIOTECA_GUI=ON
	cmake --build $(BUILD)

# make sem_gui: o nucleo e o terminal, sem procurar o Qt (A4)
sem_gui:
	cmake -S . -B $(BUILD_SEM_GUI) -DBIBLIOTECA_GUI=OFF
	cmake --build $(BUILD_SEM_GUI)

roda: all
	./$(TERMINAL)

janela: all
	./$(GUI)

verifica:
	cmake -S . -B $(BUILD) -DBIBLIOTECA_GUI=ON
	cmake --build $(BUILD) --clean-first
	./$(TERMINAL) > $(BUILD)/saida.txt
	@test "$$(tail -n 1 $(BUILD)/saida.txt)" = "vivos=0" && echo "verifica: OK - a ultima linha e vivos=0" || (echo "verifica: FALHOU - a ultima linha nao e vivos=0" && exit 1)

limpa:
	rm -rf $(BUILD) $(BUILD_SEM_GUI)
