# language: pt
Funcionalidade: Sistemas formados por sistemas (Composite)
  Como gestora da prefeitura
  Quero ver as ocorrências ativas por sistema, regional e equipe
  Para acompanhar a carga de trabalho em qualquer nível

  Cenário: O município soma as ocorrências de todos os níveis
    Dado que a equipe 2 tem 2 ocorrências ativas e a equipe 3 tem 1
    E que o sistema "Ouro Preto" contém a regional "Centro" com a equipe 2 e a regional "Bairros" com a equipe 3
    Quando a gestora consulta as ocorrências ativas de cada sistema
    Então "Centro" mostra 2, "Bairros" mostra 1 e "Ouro Preto" mostra 3

  Cenário: A estrutura é sempre uma árvore
    Dado que a regional "Centro" já pertence ao sistema "Ouro Preto"
    Quando alguém tenta incluir "Centro" em outro sistema ou incluir "Ouro Preto" dentro de "Centro"
    Então as duas inclusões são recusadas
