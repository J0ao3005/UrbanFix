/**
 * \file mundo.cpp
 * \brief Montagem do componente e dos atores usados pelos cenários BDD.
 */

#undef NDEBUG
#include "mundo.h"

#include <cassert>

#include "dados_ocorrencia.h"
#include "dados_usuario.h"
#include "execucao_os.h"

Mundo::Mundo(IAcessoDados* dados)
    : fabrica(criarFabricaUrbanFix()),
      usuarios(fabrica->criarServicoUsuarios()),
      ocorrencias(fabrica->criarServicoOcorrencias()),
      ordens(fabrica->criarServicoOrdensServico()),
      admin(1, DadosUsuario("Admin", Data(1975, 1, 1), "Prefeitura", Papel::ADMINISTRADOR)),
      carlos(), pedro(), marina(), joao(),
      sAdmin(admin), sCarlos(carlos), sPedro(pedro), sMarina(marina), sJoao(joao),
      ocJoao(0), ocMarina(0), osCarlos(0), osPedro(0), osMarina(0) {
    repositorio().setStorage(0);
    repositorio().clear();
    if (dados) {
        const bool conectou = repositorio().setStorage(dados);  // injeção do armazenamento
        assert(conectou);
        (void)conectou;
    }

    ocorrencias.add(fabrica->criarRegraCapacidadeEquipe(5, 1));

    const int idAdmin = usuarios.add(sAdmin);
    assert(usuarios.registrar(DadosUsuario("Carlos Mendes", Data(1992, 7, 15), "Prefeitura",
                                           Papel::EQUIPE_CAMPO, 2), carlos, idAdmin));
    assert(usuarios.registrar(DadosUsuario("Pedro Alves", Data(1990, 2, 3), "Prefeitura",
                                           Papel::EQUIPE_CAMPO, 3), pedro, idAdmin));
    assert(usuarios.registrar(DadosUsuario("Marina Costa", Data(1985, 4, 10), "Prefeitura",
                                           Papel::GESTOR, 2), marina, idAdmin));
    assert(usuarios.registrar(DadosUsuario("Joao Silva", Data(1998, 5, 20), "Comunidade",
                                           Papel::CIDADAO), joao, idAdmin));

    ocJoao = ocorrencias.add(sJoao);
    ocMarina = ocorrencias.add(sMarina);
    osCarlos = ordens.add(sCarlos);
    osPedro = ordens.add(sPedro);
    osMarina = ordens.add(sMarina);
}

Mundo::~Mundo() {
    delete fabrica;
    repositorio().setStorage(0);
    repositorio().clear();
}

int Mundo::joaoRegistra(const std::string& local, const Data& data, const std::string& porte,
                        int equipe, const std::string& horario) {
    Ocorrencia criada;
    const DadosOcorrencia dados("Buraco na via", data, horario, local, "buraco.jpg",
                                "Pavimentacao", porte, equipe);
    return ocorrencias.registrar(dados, criada, ocJoao) ? criada.id() : 0;
}

bool Mundo::executa(int sessaoEquipe, int protocolo, const Data& data, const std::string& horario) {
    return ordens.record(protocolo,
                         ExecucaoOS(protocolo, SituacaoExecucao::CONCLUIDA, "reparo.jpg", data, horario),
                         sessaoEquipe);
}

std::string Mundo::situacao(int protocolo) const {
    const Ocorrencia* oc = repositorio().findOccurrence(protocolo);
    return oc ? oc->status() : "";
}

std::string Mundo::situacaoExecucao(int protocolo) const {
    const ExecucaoOS* ex = repositorio().findExecution(protocolo);
    return ex ? ex->status() : "";
}
