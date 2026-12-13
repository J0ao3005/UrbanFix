# language: pt
Funcionalidade: Persistência dos dados (Data Mapper)
  Como prefeitura
  Quero que os registros fiquem guardados no banco
  Para não perder nada quando o aplicativo é fechado

  Cenário: Os registros sobrevivem ao fechamento do aplicativo
    Dado que o repositório recebeu um banco de dados injetado
    Quando João registra uma ocorrência e Carlos registra a execução
    Então o banco guarda os usuários, a ocorrência e a execução
    E ao reabrir o banco os mesmos dados são recarregados e os protocolos continuam a partir do último
