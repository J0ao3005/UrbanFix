#include "execucao_os.h"

// ------------------------------------------------------------------ corpo (ExecucaoOSBody)

// Construtor (padrão quando chamado sem argumentos).
ExecucaoOSBody::ExecucaoOSBody(int idOcorrencia, const std::string& situacao,
                               const std::string& fotoComprovacao, const Data& data,
                               const std::string& horario)
    : idOcorrencia_(idOcorrencia), situacao_(situacao), foto_(fotoComprovacao), data_(data),
      horario_(horario), idEquipe_(0), recordedAt_(0) {}

// Construtor de cópia: copia os campos; o contador de referências recomeça em zero.
ExecucaoOSBody::ExecucaoOSBody(const ExecucaoOSBody& outro)
    : Body(), idOcorrencia_(outro.idOcorrencia_), situacao_(outro.situacao_), foto_(outro.foto_),
      data_(outro.data_), horario_(outro.horario_), idEquipe_(outro.idEquipe_),
      recordedAt_(outro.recordedAt_) {}

// Destrutor: nada a liberar.
ExecucaoOSBody::~ExecucaoOSBody() {}

int ExecucaoOSBody::occurrenceId() const { return idOcorrencia_; }
std::string ExecucaoOSBody::status() const { return situacao_; }
std::string ExecucaoOSBody::proofPhoto() const { return foto_; }
Data ExecucaoOSBody::date() const { return data_; }
std::string ExecucaoOSBody::time() const { return horario_; }
int ExecucaoOSBody::teamId() const { return idEquipe_; }
std::time_t ExecucaoOSBody::recordedAt() const { return recordedAt_; }

// Guarda a equipe e o instante do registro.
void ExecucaoOSBody::attach(int idEquipe, std::time_t quando) {
    idEquipe_ = idEquipe;
    recordedAt_ = quando;
}

// ------------------------------------------------------------------ handle (ExecucaoOS)

// Construtor (padrão quando chamado sem argumentos): troca o corpo padrão pelo corpo com os valores.
ExecucaoOS::ExecucaoOS(int idOcorrencia, const std::string& situacao,
                       const std::string& fotoComprovacao, const Data& data,
                       const std::string& horario)
    : Handle<ExecucaoOSBody>() {
    trocarCorpo(pImpl_, new ExecucaoOSBody(idOcorrencia, situacao, fotoComprovacao, data, horario));
}

// Construtor de cópia: compartilha o corpo (mais uma referência).
ExecucaoOS::ExecucaoOS(const ExecucaoOS& outra) : Handle<ExecucaoOSBody>(outra) {}

// Atribuição: o Handle<ExecucaoOSBody> cuida da contagem de referências e da auto-atribuição.
ExecucaoOS& ExecucaoOS::operator=(const ExecucaoOS& outra) {
    Handle<ExecucaoOSBody>::operator=(outra);
    return *this;
}

// Destrutor: o Handle<ExecucaoOSBody> solta a referência.
ExecucaoOS::~ExecucaoOS() {}

int ExecucaoOS::occurrenceId() const { return pImpl_->occurrenceId(); }
std::string ExecucaoOS::status() const { return pImpl_->status(); }
std::string ExecucaoOS::proofPhoto() const { return pImpl_->proofPhoto(); }
Data ExecucaoOS::date() const { return pImpl_->date(); }
std::string ExecucaoOS::time() const { return pImpl_->time(); }
int ExecucaoOS::teamId() const { return pImpl_->teamId(); }
std::time_t ExecucaoOS::recordedAt() const { return pImpl_->recordedAt(); }

// Altera a execução: copy-on-write, para não mudar as outras cópias que dividem o corpo.
void ExecucaoOS::attach(int idEquipe, std::time_t quando) {
    separarCorpo(pImpl_);
    pImpl_->attach(idEquipe, quando);
}
