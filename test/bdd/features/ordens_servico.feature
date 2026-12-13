# language: pt
Funcionalidade: Execução de ordens de serviço e SLA
  Como equipe de campo
  Quero registrar a execução das ordens de serviço
  Para que a prefeitura acompanhe o cumprimento do SLA

  Contexto:
    Dado que João registrou uma ocorrência para a equipe 2 em 13/10/2026 às 10:15

  Cenário: Execução dentro do prazo de 48 horas
    Quando Carlos, da equipe 2, registra a execução em 14/10/2026 às 14:15 com foto
    Então a execução fica "Concluida"
    E a ocorrência passa para "Realizada"
    E o percentual de SLA cumprido da equipe 2 é 100%

  Cenário: Execução depois do prazo
    Quando Carlos registra a execução em 15/10/2026 às 11:15, 49 horas depois
    Então a execução fica "Concluida com Atraso"

  Cenário: Equipe de outra área não executa a OS
    Quando Pedro, da equipe 3, tenta registrar a execução
    Então o registro é recusado e a ocorrência continua "Confirmada"

  Cenário: Prazo de SLA escolhido pela aplicação
    Dado que a aplicação configurou o prazo de SLA em 24 horas
    Quando Carlos registra a execução 26 horas depois da abertura
    Então a execução fica "Concluida com Atraso"
