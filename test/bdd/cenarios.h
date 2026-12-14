#ifndef URBANFIX_BDD_CENARIOS_H
#define URBANFIX_BDD_CENARIOS_H

/**
 * \file cenarios.h
 * \brief Uma função por funcionalidade (arquivo .feature); cada uma executa os seus cenários.
 *
 * Todas: Entradas: nenhuma. Saída: nenhuma (um assert interrompe no passo que falhar).
 */

/** features/registro_ocorrencias.feature */
void funcionalidadeRegistroOcorrencias();
/** features/ordens_servico.feature */
void funcionalidadeOrdensServico();
/** features/sistemas.feature */
void funcionalidadeSistemas();
/** features/persistencia.feature */
void funcionalidadePersistencia();

#endif
