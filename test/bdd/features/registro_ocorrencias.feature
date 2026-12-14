# language: pt
Funcionalidade: Registro de ocorrências urbanas
  Como cidadão de Ouro Preto
  Quero registrar problemas da cidade
  Para que a equipe de campo responsável faça o reparo dentro do prazo

  Contexto:
    Dado que a prefeitura usa a regra de capacidade de 5 ocorrências ativas e 1 serviço pesado por dia por equipe
    E que o cidadão João, a equipe de campo 2 (Carlos) e a gestora Marina estão cadastrados

  Cenário: Cidadão registra uma ocorrência leve
    Quando João registra um buraco leve na "Rua Treze, 23" para a equipe 2
    Então a ocorrência fica "Confirmada" com um protocolo novo
    E o prazo de resolução é de 48 horas a partir da abertura

  Cenário: Segundo serviço pesado no mesmo dia é recusado
    Dado que João já registrou um serviço pesado para a equipe 2 em 13/10/2026
    Quando João registra outro serviço pesado para a equipe 2 no mesmo dia
    Então o registro é recusado pela regra de capacidade

  Cenário: Endereço com serviço ativo na mesma categoria é recusado
    Dado que existe uma ocorrência ativa de pavimentação na "Rua Treze, 23"
    Quando João registra outra ocorrência de pavimentação no mesmo endereço
    Então o registro é recusado

  Cenário: Só o cidadão registra ocorrências
    Quando a gestora Marina tenta registrar uma ocorrência
    Então o registro é recusado
