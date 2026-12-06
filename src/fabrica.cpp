#include "fabrica.h"

#include "regra_capacidade_equipe.h"
#include "servico_ocorrencias.h"
#include "servico_ordens_servico.h"
#include "servico_usuarios.h"

// Cada função instancia a classe concreta e devolve só a interface.

IServicoUsuarios* criarServicoUsuarios() { return new ServicoUsuarios(); }

IServicoOcorrencias* criarServicoOcorrencias() { return new ServicoOcorrencias(); }

IServicoOrdensServico* criarServicoOrdensServico() { return new ServicoOrdensServico(); }

Regra<DadosOcorrencia>* criarRegraCapacidadeEquipe(int maxAtivas, int maxPesadosDia) {
    return new RegraCapacidadeEquipe(maxAtivas, maxPesadosDia);
}
