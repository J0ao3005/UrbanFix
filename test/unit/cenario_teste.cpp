#include "cenario_teste.h"

#include <iostream>

#include "../../src/constantes.h"
#include "../../src/dados_usuario.h"
#include "../../src/i_repositorio.h"
#include "../../src/servico_usuarios.h"

// Cadastra o elenco pelo próprio serviço (assim os ids e as validações são os reais).
CenarioTeste::CenarioTeste()
    : admin(1, DadosUsuario("Admin", Data(1975, 1, 1), "Prefeitura", Papel::ADMINISTRADOR)),
      sistema(2, DadosUsuario("Sistema", Data(1980, 1, 1), "Prefeitura", Papel::SISTEMA)),
      carlos(), pedro(), marina(), joao(), maria(),
      sAdmin(admin), sSistema(sistema), sCarlos(carlos), sPedro(pedro), sMarina(marina),
      sJoao(joao), sMaria(maria) {
    repositorio().clear();
    ServicoUsuarios usuarios;
    int id = usuarios.add(sAdmin);
    usuarios.registrar(DadosUsuario("Carlos Mendes", Data(1992, 7, 15), "Prefeitura", Papel::EQUIPE_CAMPO, 2), carlos, id);
    usuarios.registrar(DadosUsuario("Pedro Alves", Data(1990, 1, 9), "Prefeitura", Papel::EQUIPE_CAMPO, 3), pedro, id);
    usuarios.registrar(DadosUsuario("Marina Costa", Data(1985, 4, 10), "Prefeitura", Papel::GESTOR, 2), marina, id);
    usuarios.registrar(DadosUsuario("Joao Silva", Data(1998, 5, 20), "Comunidade", Papel::CIDADAO), joao, id);
    usuarios.registrar(DadosUsuario("Maria Souza", Data(2001, 8, 3), "Comunidade", Papel::CIDADAO), maria, id);
}

CenarioTeste::~CenarioTeste() { repositorio().clear(); }

DadosOcorrencia dadosOcorrencia(const std::string& local, const Data& data, const std::string& porte,
                                int equipe, const std::string& categoria, const std::string& foto,
                                const std::string& horario) {
    return DadosOcorrencia("Buraco na via", data, horario, local, foto, categoria, porte, equipe);
}

void aprovado(const char* classe, int testes) {
    std::cout << "  [ok] " << classe << " (" << testes << " testes)" << std::endl;
}
