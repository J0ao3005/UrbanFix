#include "utilitarios.h"

#include <cstdio>

#include "constantes.h"

// Corta os espaços das pontas.
std::string aparar(const std::string& texto) {
    const std::string espacos = " \t\r\n";
    std::string::size_type inicio = texto.find_first_not_of(espacos);
    if (inicio == std::string::npos) return "";
    std::string::size_type fim = texto.find_last_not_of(espacos);
    return texto.substr(inicio, fim - inicio + 1);
}

// "dd/mm/aaaa" ou "aaaa-mm-dd"; vazio vira a data nula.
bool textoParaData(const std::string& texto, Data& data) {
    const std::string t = aparar(texto);
    if (t.empty()) {
        data = Data();
        return true;
    }
    int p1 = 0, p2 = 0, p3 = 0;
    char extra = 0;
    if (std::sscanf(t.c_str(), "%d/%d/%d%c", &p1, &p2, &p3, &extra) == 3) {
        data = Data(p3, p2, p1);
        return true;
    }
    if (std::sscanf(t.c_str(), "%d-%d-%d%c", &p1, &p2, &p3, &extra) == 3) {
        data = Data(p1, p2, p3);
        return true;
    }
    return false;
}

// Limites nulos não restringem.
bool dentroDoPeriodo(const Data& data, const Data& inicio, const Data& fim) {
    if (!inicio.isNull() && data < inicio) return false;
    if (!fim.isNull() && fim < data) return false;
    return true;
}

bool visaoTotal(const std::string& papel) {
    return papel == Papel::GESTOR || papel == Papel::ADMINISTRADOR;
}

bool papelCadastravel(const std::string& papel) {
    return papel == Papel::CIDADAO || papelComEquipe(papel);
}

bool papelComEquipe(const std::string& papel) {
    return papel == Papel::EQUIPE_CAMPO || papel == Papel::GESTOR;
}

bool porteValido(const std::string& porte) { return porte == Porte::LEVE || porte == Porte::PESADO; }

bool situacaoExecucaoValida(const std::string& situacao) {
    return situacao == SituacaoExecucao::CONCLUIDA || situacao == SituacaoExecucao::CONCLUIDA_ATRASO ||
           situacao == SituacaoExecucao::IMPEDIDA;
}
