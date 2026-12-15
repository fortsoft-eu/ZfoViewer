# ZFO Viewer

[Čeština](README.cs-CZ.md) · [English (US)](../README.md) · [English (UK)](README.en-GB.md) · [English
(Australia)](README.en-AU.md) · [Deutsch](README.de-DE.md) · [Français](README.fr-FR.md) ·
[Español](README.es-ES.md) · [Italiano](README.it-IT.md) · [Português](README.pt-PT.md) ·
[Polski](README.pl-PL.md) · [Slovenčina](README.sk-SK.md) · [Dansk](README.da-DK.md) ·
[Suomi](README.fi-FI.md) · [Íslenska](README.is-IS.md) · [Norsk (bokmål)](README.nb-NO.md) ·
[Svenska](README.sv-SE.md) · [Türkçe](README.tr-TR.md) · [Eesti](README.et-EE.md) · [Gaeilge](README.ga-IE.md)
· [Lietuvių](README.lt-LT.md) · [Latviešu](README.lv-LV.md) · [Magyar](README.hu-HU.md) ·
[Malti](README.mt-MT.md) · [Nederlands](README.nl-NL.md) · [Română](README.ro-RO.md) ·
[Ελληνικά](README.el-GR.md) · [Bosanski](README.bs-Latn-BA.md) · [Hrvatski](README.hr-HR.md) ·
[Slovenščina](README.sl-SI.md) · [Crnogorski](README.cnr-ME.md) · [Беларуская](README.be-BY.md) ·
[Български](README.bg-BG.md) · [Македонски](README.mk-MK.md) · [Српски](README.sr-Cyrl-RS.md) ·
[Українська](README.uk-UA.md) · [Русский](README.ru-RU.md)

ZFO Viewer lê mensagens ISDS checas e comprovativos de notificação numa interface Win32 nativa.

## FICHEIROS E SEPARADORES

Escolha Ficheiro > Abrir (Ctrl+O) ou Abrir pasta, largue os ficheiros ZFO na janela ou no ícone da aplicação
ou passe os nomes dos ficheiros na linha de comandos. Cada mensagem tem o seu próprio separador. Ctrl+Tab e
Ctrl+Shift+Tab mudam de separador. Ctrl+W ou um clique com o botão do meio fecha um separador. Ficheiro >
Fechar tudo fecha todos os separadores. O menu Ficheiro recorda oito ficheiros recentes. Ficheiro > Guardar
uma cópia como guarda o ZFO original inalterado, incluindo o seu envelope e anexos, e mantém o separador atual
aberta no ficheiro original. Alt+F4 sai da aplicação.

## LER MENSAGENS

A pré-visualização da mensagem apresenta todos os metadados disponíveis, incluindo campos vazios e extensões.
Clique no nome de um anexo para o abrir na aplicação associada ou clique em Guardar junto do mesmo para
guardar uma cópia. Clique com o botão direito do rato no texto, num separador ou na barra de estado do menu de
contexto correspondente.

Opções > Ampliar (Ctrl++), Diminuir zoom (Ctrl+-) e Tamanho real (100%) (Ctrl+0) alteram o zoom para mensagens
e origem XML. Os atalhos suportam o teclado principal e o teclado numérico. Cada separador mantém o seu
próprio zoom.

## FONTE E EXPORTAÇÃO XML

“Realce a cores” ativa ou desativa as cores da vista atual. As definições da mensagem e do XML são
independentes. Opções > Ver fonte XML (Ctrl+U) abre o XML formatado num novo separador. Este comando está
desativado num separador de origem. A repetição do comando seleciona o separador de origem existente. Ficheiro
> Exportar (Ctrl+E) oferece ANSI, UTF-8, UTF-8 BOM, UTF-16 BE BOM, UTF-16 LE BOM, RTF, ODT, DOCX, HTML 4.01
Strict, XHTML 1.1, XML, BMP, GIF, JPEG, PNG, TIFF, WebP. O ODT e o DOCX não requerem o Office. A exportação
XML utiliza o mesmo recuo que a vista de origem.

## LOCALIZAR

“Localizar” (Ctrl+F) procura na mensagem ativa, XML, ajuda ou licença. F3 encontra a ocorrência seguinte e
Shift+F3 a anterior. As opções controlam maiúsculas, sentido, palavras completas e limites de linha. As
expressões regulares usam ECMAScript com correspondência multilinha; nesse modo as opções separadas de
palavras e limites de linha ficam desativadas. O histórico também repõe as opções da pesquisa escolhida.

## IMPRIMIR

“Configurar página” define margens e opções de impressão. “Imprimir” (Ctrl+P) imprime a mensagem ativa, XML,
ajuda ou texto da licença.

## PREFERÊNCIAS

“Preferências” (Ctrl+G) disponibiliza 36 idiomas para a interface e a ajuda. O primeiro arranque segue o
idioma do Windows ou usa inglês dos EUA se não for suportado; a escolha manual é memorizada. Os tipos de letra
da mensagem e do XML são independentes. Os botões de valores predefinidos repõem o tipo de letra de mensagens
do sistema e Consolas 9 pt para XML, sem alterar a interface, a ajuda ou a licença. Os dois realces estão
ativos inicialmente; nas mensagens só são coloridos os títulos das secções. Os limites iniciais são 80
carateres nos separadores e 40 no título, com valores permitidos entre 8 e 255. Fechar com duplo clique,
permitir várias instâncias e o deslocamento suave estão desativados inicialmente. “Memorizar os últimos
ficheiros abertos” também está desativado. Quando ativo, o próximo arranque sem ficheiros como argumentos
restaura as mensagens abertas ao sair, ignorando ficheiros em falta. A lista de ficheiros recentes é
independente e a sua limpeza é imediata. OK e “Aplicar” guardam as alterações; “Cancelar” descarta as
posteriores à última aplicação.

## FERRAMENTAS

“Ferramentas” > “Renomear e remover duplicados” abre a ferramenta. Escolha uma pasta e passe as partes do nome
para a lista da direita com as setas ou um duplo clique; as setas para cima e para baixo mudam a ordem. Partes
disponíveis: Data de notificação (YYYYMMDD); Data de notificação (YYYY-MM-DD); Hora de notificação (HHMM);
Hora de notificação (HH.MM); ID da mensagem; Recebido / enviado (R/E); ID da minha caixa de dados; Assunto
(ASCII). Seleção inicial: Data de notificação (YYYY-MM-DD); ID da mensagem; Recebido / enviado; Assunto
(ASCII); a hora não está selecionada. Separadores: Espaço; Hífen; Sublinhado. A pré-visualização mostra o
nome.

Os dados vêm do XML, nunca do nome anterior. A sua caixa é a do destinatário nas mensagens recebidas e a do
remetente nas enviadas. A data e a hora usam dmAcceptanceTime em CET/CEST, não o depósito na caixa. A falta de
dados necessários impede a mudança de nome. Primeiro converte-se o assunto para ASCII; depois encurta-se
apenas o assunto, sem reticências, para que o nome completo com separadores, número e extensão respeite o
comprimento dos nomes dos separadores. As colisões acrescentam [1], [2], etc.

“Converter” também percorre subpastas e muda progressivamente os nomes dos ZFO no local original. A barra de
estado mostra o caminho atual e depois o resultado. As definições e o fecho ficam bloqueados durante o
trabalho; o formulário permanece aberto no fim. Seleção, ordem e separador são memorizados. A pasta só é
guardada se o texto mudar e ela existir.

Os duplicados têm de ter o mesmo ID, sentido e conteúdo completo, incluindo anexos. Os antigos serão
eliminados definitivamente; fica a cópia com a marca temporal de assinatura ou arquivo mais recente do
envelope CMS. Antes de eliminar, compara-se novamente o conteúdo completo com os ficheiros bloqueados. A
ferramenta não verifica assinaturas nem descodifica anexos. Marcas ilegíveis impedem a eliminação automática.
Ficheiros desaparecidos, alterados ou impossíveis de bloquear são ignorados; surge um aviso depois de
processar os restantes.

## ASSINATURAS

O visualizador verifica offline as assinaturas criptográficas do envelope CMS e dos tokens de marca temporal.
A ferramenta de mudança de nomes compara o conteúdo e lê as marcas temporais sem verificar assinaturas. Não
são verificados a confiança nos certificados, a sua revogação, a ligação da marca temporal à mensagem nem a
validade da assinatura a longo prazo.

## Compilação

Abra o ZfoViewer.slnx no Visual Studio 2026 ou utilize uma linha de comandos para programadores:

```text
msbuild ZfoViewer.slnx /p:Configuration=Release /p:Platform=x86
```

O projeto é direcionado para o Windows Vista e posterior, utilizando a v145, Windows SDK 10.0, Unicode Win32,
C++20 e um runtime C++ ligado estaticamente na configuração Release. Os avisos do compilador utilizam o nível
4 (`/W4`) em ambas as configurações. O Windows XP não é compatível. Os resultados da compilação vão para a
raiz da solução, sob o nome de configuração selecionado.

A etapa de preparação de recursos empacota a DLL WebP fornecida. O PackageRelease.ps1 baseia-se no fluxo de
trabalho de assinatura e empacotamento existente e opera num executável Release já construído. Empacotar e
assinar são ações separadas do utilizador; uma compilação normal não cria um ZIP.

A aplicação é disponibilizada sob a licença MIT. O libwebp incluído utiliza a sua própria licença; consulte
[license.txt](../license.txt).
