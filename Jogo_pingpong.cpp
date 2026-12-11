// PONG em C++ para consola (Windows) - Code::Blocks / MinGW
// Jogador (W / S) contra a AI (raquete da direita)
// ESC: sair

#include <iostream>
#include <string>
#include <vector>
#include <cstdlib>
#include <ctime>
#include <windows.h>
#include <conio.h>

using namespace std;

const int LARGURA    = 60;
const int ALTURA     = 20;
const int RAQUETE    = 5;
const int PONTOS_MAX = 5;
const int X_JOGADOR  = 2;
const int X_AI       = LARGURA - 3;

struct Jogo {
    int bolaX, bolaY;
    int dirX, dirY;
    int raqueteJogador, raqueteAI;
    int pontosJogador, pontosAI;
};

void irPara(int x, int y) {
    COORD c;
    c.X = (SHORT)x;
    c.Y = (SHORT)y;
    SetConsoleCursorPosition(GetStdHandle(STD_OUTPUT_HANDLE), c);
}

void esconderCursor() {
    CONSOLE_CURSOR_INFO info;
    info.dwSize = 1;
    info.bVisible = FALSE;
    SetConsoleCursorInfo(GetStdHandle(STD_OUTPUT_HANDLE), &info);
}

bool tecla(int vk) {
    return (GetAsyncKeyState(vk) & 0x8000) != 0;
}

void reiniciarBola(Jogo &j, int sentido) {
    j.bolaX = LARGURA / 2;
    j.bolaY = ALTURA / 2;
    j.dirX = sentido;
    j.dirY = (rand() % 2 == 0) ? 1 : -1;
}

void desenhar(const Jogo &j) {
    vector<string> campo(ALTURA, string(LARGURA, ' '));

    for (int y = 0; y < ALTURA; y += 2)
        campo[y][LARGURA / 2] = ':';

    for (int i = 0; i < RAQUETE; i++) {
        campo[j.raqueteJogador + i][X_JOGADOR] = '|';
        campo[j.raqueteAI + i][X_AI] = '|';
    }

    campo[j.bolaY][j.bolaX] = 'O';

    string ecra;
    ecra += "  PONG    Tu: " + to_string(j.pontosJogador) +
            "    AI: " + to_string(j.pontosAI) +
            "    (W/S = mover, ESC = sair)      \n";
    ecra += string(LARGURA + 2, '#') + "\n";
    for (int y = 0; y < ALTURA; y++)
        ecra += "#" + campo[y] + "#\n";
    ecra += string(LARGURA + 2, '#') + "\n";

    irPara(0, 0);
    cout << ecra;
}

void moverRaquete(int &pos, int delta) {
    pos += delta;
    if (pos < 0) pos = 0;
    if (pos > ALTURA - RAQUETE) pos = ALTURA - RAQUETE;
}

void atualizarBola(Jogo &j) {
    int nx = j.bolaX + j.dirX;
    int ny = j.bolaY + j.dirY;

    if (ny < 0 || ny >= ALTURA) {
        j.dirY = -j.dirY;
        ny = j.bolaY + j.dirY;
    }

    if (nx == X_JOGADOR && ny >= j.raqueteJogador && ny < j.raqueteJogador + RAQUETE) {
        j.dirX = 1;
        int centro = j.raqueteJogador + RAQUETE / 2;
        if (ny < centro) j.dirY = -1;
        else if (ny > centro) j.dirY = 1;
        nx = j.bolaX + j.dirX;
    }
    else if (nx == X_AI && ny >= j.raqueteAI && ny < j.raqueteAI + RAQUETE) {
        j.dirX = -1;
        int centro = j.raqueteAI + RAQUETE / 2;
        if (ny < centro) j.dirY = -1;
        else if (ny > centro) j.dirY = 1;
        nx = j.bolaX + j.dirX;
    }

    if (nx < 0) {
        j.pontosAI++;
        reiniciarBola(j, 1);
        Sleep(600);
        return;
    }
    if (nx >= LARGURA) {
        j.pontosJogador++;
        reiniciarBola(j, -1);
        Sleep(600);
        return;
    }

    j.bolaX = nx;
    j.bolaY = ny;
}

// AI: segue a bola, mas so reage a cada 2 frames (para ser possivel ganhar-lhe)
void moverAI(Jogo &j, int frame) {
    if (frame % 2 != 0) return;
    int centro = j.raqueteAI + RAQUETE / 2;
    if (j.bolaX > LARGURA / 2) {
        if (j.bolaY < centro) moverRaquete(j.raqueteAI, -1);
        else if (j.bolaY > centro) moverRaquete(j.raqueteAI, 1);
    }
}

int main() {
    srand((unsigned)time(0));
    esconderCursor();

    while (true) {
        Jogo j;
        j.raqueteJogador = j.raqueteAI = (ALTURA - RAQUETE) / 2;
        j.pontosJogador = j.pontosAI = 0;
        reiniciarBola(j, (rand() % 2 == 0) ? 1 : -1);

        system("cls");
        cout << "\n\n\n          P O N G  -  Tu contra a AI\n\n";
        cout << "          W / S = mover a raquete\n";
        cout << "          Primeiro a " << PONTOS_MAX << " pontos ganha!\n\n";
        cout << "          Prima uma tecla para comecar (ESC para sair)...";
        if (_getch() == 27) break;
        system("cls");

        int frame = 0;
        bool sair = false;

        while (j.pontosJogador < PONTOS_MAX && j.pontosAI < PONTOS_MAX) {
            if (tecla(VK_ESCAPE)) { sair = true; break; }

            if (tecla('W')) moverRaquete(j.raqueteJogador, -1);
            if (tecla('S')) moverRaquete(j.raqueteJogador, 1);

            moverAI(j, frame);

            if (frame % 2 == 0) atualizarBola(j);

            desenhar(j);
            Sleep(30);
            frame++;
        }

        if (sair) break;

        system("cls");
        cout << "\n\n\n          FIM DE JOGO!\n\n";
        cout << (j.pontosJogador > j.pontosAI ? "          Ganhaste!\n" : "          A AI venceu!\n");
        cout << "\n          Resultado: " << j.pontosJogador << " - " << j.pontosAI << "\n";
        cout << "\n          Prima uma tecla para jogar outra vez...";
        _getch();
    }

    return 0;
}
