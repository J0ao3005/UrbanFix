#ifndef URBANFIX_CONSTANTES_H
#define URBANFIX_CONSTANTES_H

#include <string>

// Valores de domínio usados em todo o framework (um único lugar para cada texto).

namespace Papel {
const std::string CIDADAO = "Cidadao";
const std::string EQUIPE_CAMPO = "Equipe de Campo";
const std::string GESTOR = "Gestor Publico";
const std::string ADMINISTRADOR = "Administrador";  // criado na carga inicial
const std::string SISTEMA = "Sistema";              // usuário interno das rotinas automáticas
}

namespace SituacaoOcorrencia {
const std::string CONFIRMADA = "Confirmada";  // ativa: ocupa vaga na fila da equipe
const std::string REALIZADA = "Realizada";    // OS concluída (no prazo ou com atraso)
const std::string IMPEDIDA = "Impedida";      // OS registrada como impedida
}

namespace SituacaoExecucao {
const std::string CONCLUIDA = "Concluida";                // dentro do SLA
const std::string CONCLUIDA_ATRASO = "Concluida com Atraso";  // fora do SLA
const std::string IMPEDIDA = "Impedida";
}

namespace Porte {
const std::string LEVE = "Leve";
const std::string PESADO = "Pesado";
}

namespace SituacaoPendencia {
const std::string ABERTA = "Aberta";
const std::string TRATADA = "Tratada";
}

namespace Sla {
const int HORAS = 48;  // KPI 3: resolução em até 48 h
}

#endif
