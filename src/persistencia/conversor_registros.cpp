/**
 * \file conversor_registros.cpp
 * \brief Implementação da conversão entidade <-> registro.
 */

#include "conversor_registros.h"

#include <cstdio>

#include "dados_ocorrencia.h"
#include "dados_usuario.h"
#include "utilitarios.h"

std::string dataParaRegistro(const Data& data) {
    if (data.isNull()) return "";
    char buf[16];
    std::sprintf(buf, "%04d-%02d-%02d", data.year(), data.month(), data.day());
    return std::string(buf);
}

Data registroParaData(const std::string& texto) {
    Data lida;
    if (!textoParaData(texto, lida) || (!lida.isNull() && !lida.valid())) return Data();
    return lida;
}

// ------------------------------------------------------------------ entidade -> registro

RegistroUsuario paraRegistro(const Usuario& usuario) {
    RegistroUsuario r;
    r.id = usuario.id();
    r.nome = usuario.details().name();
    r.nascimento = dataParaRegistro(usuario.details().birth());
    r.vinculo = usuario.details().bond();
    r.papel = usuario.details().role();
    r.idEquipe = usuario.details().teamId();
    return r;
}

RegistroOcorrencia paraRegistro(const Ocorrencia& ocorrencia) {
    const DadosOcorrencia& d = ocorrencia.details();
    RegistroOcorrencia r;
    r.id = ocorrencia.id();
    r.idCidadao = ocorrencia.citizenId();
    r.titulo = d.title();
    r.data = dataParaRegistro(d.date());
    r.horario = d.startTime();
    r.local = d.place();
    r.foto = d.photo();
    r.categoria = d.category();
    r.porte = d.weight();
    r.idEquipe = d.teamId();
    r.situacao = ocorrencia.status();
    return r;
}

RegistroExecucao paraRegistro(const ExecucaoOS& execucao) {
    RegistroExecucao r;
    r.idOcorrencia = execucao.occurrenceId();
    r.situacao = execucao.status();
    r.foto = execucao.proofPhoto();
    r.data = dataParaRegistro(execucao.date());
    r.horario = execucao.time();
    r.idEquipe = execucao.teamId();
    r.registradaEm = static_cast<long>(execucao.recordedAt());
    return r;
}

RegistroPendencia paraRegistro(const PendenciaSLA& pendencia) {
    RegistroPendencia r;
    r.id = pendencia.id();
    r.idOcorrencia = pendencia.occurrenceId();
    r.idEquipe = pendencia.teamId();
    r.estado = pendencia.status();
    return r;
}

RegistroAlerta paraRegistro(const Alerta& alerta) {
    RegistroAlerta r;
    r.idDestinatario = alerta.recipientId();
    r.idPendencia = alerta.pendingSlaId();
    return r;
}

// ------------------------------------------------------------------ registro -> entidade

Usuario paraUsuario(const RegistroUsuario& r) {
    return Usuario(r.id, DadosUsuario(r.nome, registroParaData(r.nascimento), r.vinculo, r.papel,
                                      r.idEquipe));
}

Ocorrencia paraOcorrencia(const RegistroOcorrencia& r) {
    const DadosOcorrencia dados(r.titulo, registroParaData(r.data), r.horario, r.local, r.foto,
                                r.categoria, r.porte, r.idEquipe);
    return Ocorrencia(r.id, r.idCidadao, dados, r.situacao);
}

// A equipe e o instante do registro são anexados como no serviço de ordens de serviço.
ExecucaoOS paraExecucao(const RegistroExecucao& r) {
    ExecucaoOS e(r.idOcorrencia, r.situacao, r.foto, registroParaData(r.data), r.horario);
    if (r.idEquipe != 0 || r.registradaEm != 0)
        e.attach(r.idEquipe, static_cast<std::time_t>(r.registradaEm));
    return e;
}

PendenciaSLA paraPendencia(const RegistroPendencia& r) {
    return PendenciaSLA(r.id, r.idOcorrencia, r.idEquipe, r.estado);
}

Alerta paraAlerta(const RegistroAlerta& r) { return Alerta(r.idDestinatario, r.idPendencia); }
