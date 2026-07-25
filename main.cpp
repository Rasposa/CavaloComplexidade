#include <iostream>
#include <vector>
#include <iomanip>
#include <chrono>
#include <algorithm>

using namespace std;

const int N = 8;
const double TEMPO_LIMITE_SEGUNDOS = 600.0;

const int moveX[8] = { 2, 1, -1, -2, -2, -1,  1,  2 };
const int moveY[8] = { 1, 2,  2,  1, -1, -2, -2, -1 };

struct Resultado
{
    long long passos = 0;
    bool encontrado = false;
    bool fechado = false;
    double tempoMs = 0.0;
    double tempoUs = 0.0;
    long long tempoNs = 0;
    bool estourouTempo = false;
};

bool ehValido(int x, int y, const vector<vector<int>>& tabuleiro)
{
    return (x >= 0 && x < N && y >= 0 && y < N && tabuleiro[x][y] == 0);
}

void imprimirTabuleiro(const vector<vector<int>>& tabuleiro)
{
    cout << "\n   ";
    for (int j = 0; j < N; ++j) cout << "----";
    cout << "-\n";
    for (int i = 0; i < N; ++i) {
        cout << " | ";
        for (int j = 0; j < N; ++j)
        {
            cout << setw(2) << tabuleiro[i][j] << " | ";
        }
        cout << "\n   ";
        for (int j = 0; j < N; ++j) cout << "----";
        cout << "-\n";
    }
}

bool ehSolucaoFechada(int xFinal, int yFinal, int xInicial, int yInicial)
{
    for (int i = 0; i < 8; ++i) {
        if (xFinal + moveX[i] == xInicial && yFinal + moveY[i] == yInicial)
        {
            return true;
        }
    }
    return false;
}

bool resolverBacktracking(int x, int y, int passo, vector<vector<int>>& tabuleiro,
                         long long& passosCount, int xInit, int yInit, Resultado& res,
                         chrono::time_point<chrono::steady_clock> inicio)
{
    passosCount++;

    if (passosCount % 10000000LL == 0)
    {
        auto agora = chrono::steady_clock::now();
        double decorrido = chrono::duration<double>(agora - inicio).count();
        if (decorrido >= TEMPO_LIMITE_SEGUNDOS)
        {
            res.estourouTempo = true;
            return false;
        }
    }

    if (passo == N * N)
    {
        res.fechado = ehSolucaoFechada(x, y, xInit, yInit);
        return true;
    }

    for (int i = 0; i < 8; ++i)
    {
        int nx = x + moveX[i];
        int ny = y + moveY[i];

        if (ehValido(nx, ny, tabuleiro))
        {
            tabuleiro[nx][ny] = passo + 1;
            if (resolverBacktracking(nx, ny, passo + 1, tabuleiro, passosCount, xInit, yInit, res, inicio))
            {
                return true;
            }
            if (res.estourouTempo) return false;
            tabuleiro[nx][ny] = 0;
        }
    }
    return false;
}

void executarBacktracking(int xStart, int yStart)
{
    vector<vector<int>> tabuleiro(N, vector<int>(N, 0));
    Resultado res;
    tabuleiro[xStart][yStart] = 1;

    cout << "\n Tantativa e erro (Random ******** go) \n";

    auto inicio = chrono::steady_clock::now();
    res.encontrado = resolverBacktracking(xStart, yStart, 1, tabuleiro, res.passos, xStart, yStart, res, inicio);
    auto fim = chrono::steady_clock::now();

    res.tempoNs = chrono::duration_cast<chrono::nanoseconds>(fim - inicio).count();
    res.tempoUs = res.tempoNs / 1000.0;
    res.tempoMs = res.tempoUs / 1000.0;

    cout << "\n1. Estrategia random\n";
    if (res.encontrado)
    {
        imprimirTabuleiro(tabuleiro);
        cout << "Status: Solucao Encontrada! :D \n";
        cout << "Tempo: " << fixed << setprecision(3) << res.tempoMs << " ms (" << (res.tempoMs / 1000.0) << " s)\n";
        cout << "Passos: " << res.passos << "\n";
        cout << "Solucao: " << (res.fechado ? "FECHADA" : "ABERTA") << "\n";
    }
    else if (res.estourouTempo)
    {
        cout << "Status: INTERROMPIDO por atingir o limite de 10 minutos. :c \n";
        cout << "Tempo Decorrido: " << fixed << setprecision(3) << res.tempoMs << " ms (" << (res.tempoMs / 1000.0) << " s)\n";
        cout << "Quantidade de Passos/Iteracoes efetuadas: " << res.passos << "\n";
        cout << "O algoritmo nao conseguiu encontrar a solucao dentro do tempo estipulado.\n";
    }
    else
    {
        cout << "Solucao nao encontrada.\n";
    }
}
int obterGrau(int x, int y, const vector<vector<int>>& tabuleiro)
{
    int count = 0;
    for (int i = 0; i < 8; ++i)
    {
        if (ehValido(x + moveX[i], y + moveY[i], tabuleiro))
        {
            count++;
        }
    }
    return count;
}

struct Movimento
{
    int x, y, indice, grau;
};

bool resolverWarnsdorff(int x, int y, int passo, vector<vector<int>>& tabuleiro,
                        long long& passosCount, int xInit, int yInit, Resultado& res)
{
    passosCount++;

    if (passo == N * N)
    {
        res.fechado = ehSolucaoFechada(x, y, xInit, yInit);
        return true;
    }

    vector<Movimento> proximos;
    for (int i = 0; i < 8; ++i)
    {
        int nx = x + moveX[i];
        int ny = y + moveY[i];
        if (ehValido(nx, ny, tabuleiro))
        {
            int g = obterGrau(nx, ny, tabuleiro);
            proximos.push_back({nx, ny, i, g});
        }
    }

    sort(proximos.begin(), proximos.end(), [](const Movimento& a, const Movimento& b)
    {
        return a.grau < b.grau;
    });

    for (const auto& mov : proximos)
    {
        tabuleiro[mov.x][mov.y] = passo + 1;
        if (resolverWarnsdorff(mov.x, mov.y, passo + 1, tabuleiro, passosCount, xInit, yInit, res))
        {
            return true;
        }
        tabuleiro[mov.x][mov.y] = 0;
    }

    return false;
}

void executarWarnsdorff(int xStart, int yStart)
{
    Resultado res;

    auto inicio = chrono::steady_clock::now();

    vector<vector<int>> tabuleiro(N, vector<int>(N, 0));
    tabuleiro[xStart][yStart] = 1;
    res.encontrado = resolverWarnsdorff(xStart, yStart, 1, tabuleiro, res.passos, xStart, yStart, res);

    auto fim = chrono::steady_clock::now();

    res.tempoNs = chrono::duration_cast<chrono::nanoseconds>(fim - inicio).count();
    res.tempoUs = res.tempoNs / 1000.0;
    res.tempoMs = res.tempoUs / 1000.0;

    cout << "\n Estrategia parede \n";
    if (res.encontrado)
    {
        imprimirTabuleiro(tabuleiro);
        cout << "Status: Solucao Encontrada! :3 \n";

        if (res.tempoNs == 0)
        {
            cout << "Tempo: < 0.01 ms (< 10.00 us)\n";
        }
        else
        {
            cout << "Tempo: " << fixed << setprecision(3) << res.tempoMs << " ms ("
                 << setprecision(2) << res.tempoUs << " us / " << res.tempoNs << " ns)\n";
        }

        cout << "Quantidade de Passos: " << res.passos << "\n";
        cout << "Tipo de Solucao: " << (res.fechado ? "FECHADA" : "ABERTA") << "\n";
    }
    else
    {
        cout << "Nenhuma solucao encontrada a partir desta posicao.\n";
    }
}

int main()
{
    int x, y;

    cout << "Informe a posicao inicial do cavalo (linha e coluna de 0 a 7):\n";
    cout << "Linha (0 a 7): ";
    if (!(cin >> x)) return 0;
    cout << "Coluna (0 a 7): ";
    if (!(cin >> y)) return 0;

    if (x < 0 || x >= N || y < 0 || y >= N)
    {
        cout << "Posicao invalida! Finalizando...\n";
        return 1;
    }
    executarBacktracking(x, y);

    cout << "\n----------------------------------------\n";
    cout << "Rodando agora a estrategia parede...\n";

    executarWarnsdorff(x, y);

    return 0;
}
