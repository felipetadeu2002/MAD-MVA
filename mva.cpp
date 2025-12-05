#include <iostream>
#include <vector>
#include <iomanip>
#include <cmath>

//Estrutura para representar cada fila (recurso) do sistema
struct Recurso {
    int id;
    double taxaServico;   // (mi) Taxa de serviço dada pelo usuário
    double tempoServico;  // (S) S = 1 / mi
    double R;             // Tempo médio de resposta (Espera + Serviço)
    double W;             // Tempo médio de espera na fila
    double U;             // Utilização do servidor (0.0 a 1.0)
    double L;             // Número médio de clientes (na fila + em serviço)
};

int main() {
    // Variáveis de entrada
    int numRecursos;
    int numClientesN;

    std::cout << "=== IMPLEMENTACAO MVA (Analise do Valor Medio) ===\n\n";

    // 1. Leitura dos parametros de entrada
    std::cout << "Digite o numero de filas (recursos): ";
    std::cin >> numRecursos;

    std::cout << "Digite o numero de clientes no sistema (N): ";
    std::cin >> numClientesN;

    std::vector<Recurso> sistema(numRecursos);

    // Configuração dos recursos
    for (int i = 0; i < numRecursos; i++) {
        sistema[i].id = i + 1;
        std::cout << "\nConfiguracao da Fila " << i + 1 << ":\n";
        std::cout << "  Digite a Taxa de Servico (mu): ";
        std::cin >> sistema[i].taxaServico;

        // Validacao basica para evitar divisao por zero
        if (sistema[i].taxaServico <= 0) {
            std::cerr << "Erro: Taxa de servico deve ser maior que zero.\n";
            return 1;
        }

        // Calcula S = 1 / mu
        sistema[i].tempoServico = 1.0 / sistema[i].taxaServico;
        
        // Inicializa L (numero de clientes) com 0 para a primeira iteracao
        sistema[i].L = 0.0;
    }

    // 2. O ALGORITMO MVA (Mean Value Analysis)
    // O algoritmo é iterativo: calcula para n=1, depois n=2... até n=N.
    
    double X = 0.0; // Throughput do sistema (vazão)

    std::cout << "\n--- Iniciando calculo iterativo MVA ---\n";

    for (int n = 1; n <= numClientesN; n++) {
        double somaR = 0.0;

        // PASSO A: Calcular Tempo de Resposta (R) para cada recurso
        // Fórmula: R_k(n) = S_k * (1 + L_k(n-1))
        for (int i = 0; i < numRecursos; i++) {
            sistema[i].R = sistema[i].tempoServico * (1.0 + sistema[i].L);
            somaR += sistema[i].R;
        }

        // PASSO B: Calcular Throughput (X) do sistema para n clientes
        // Fórmula: X(n) = n / Soma(R_k)
        // (Assumindo Visitas V_k = 1 para fluxo simples)
        if (somaR > 0) {
            X = (double)n / somaR;
        } else {
            X = 0;
        }

        // PASSO C: Atualizar tamanho da fila (L) para a próxima iteração
        // Fórmula (Lei de Little): L_k(n) = X(n) * R_k(n)
        for (int i = 0; i < numRecursos; i++) {
            sistema[i].L = X * sistema[i].R;
        }
    }

    // 3. Exibição dos Resultados Finais 
    // Após o loop, as variáveis contêm os valores para N clientes.
    
    std::cout << "\n       RESULTADOS FINAIS (para N=" << numClientesN << ")\n";
    std::cout << "\nThroughput do Sistema (X): " << std::fixed << std::setprecision(4) << X << " clientes/seg\n\n";

    std::cout << std::left << std::setw(10) << "Recurso" 
              << std::setw(15) << "R (Resposta)" 
              << std::setw(15) << "W (Espera)" 
              << std::setw(15) << "U (Utilizacao)" 
              << std::setw(15) << "L (Fila)" << "\n";
    std::cout << "------------------------------------------------------------------\n";

    for (int i = 0; i < numRecursos; i++) {
        // Cálculo final de métricas derivadas
        
        // W = Tempo de Resposta - Tempo de Serviço
        sistema[i].W = sistema[i].R - sistema[i].tempoServico;
        if (sistema[i].W < 0) sistema[i].W = 0; // Correção de precisão float

        // U = X * S (Lei de Little aplicada ao servidor)
        sistema[i].U = X * sistema[i].tempoServico;

        std::cout << std::left << std::setw(10) << sistema[i].id
                  << std::setw(15) << sistema[i].R
                  << std::setw(15) << sistema[i].W
                  << std::setw(15) << sistema[i].U // Deve ser <= 1.0 (100%)
                  << std::setw(15) << sistema[i].L << "\n";
    }

    return 0;
}