# BABU-LANG Diagnostic Catalogue
**Specification status:** Normative for the Version 1 language implementation
**Document role:** Defines stable diagnostic identifiers, exact Telugu messages, triggering conditions, and reporting rules.

## 1. Diagnostic policy

1. Every user-facing compiler, interpreter, and CLI diagnostic MUST use the Telugu message text defined here.
2. Diagnostic identifiers are stable machine-readable identifiers. Their Latin spelling is intentional; the explanatory message shown to the programmer MUST be Telugu.
3. The term **స్థానం** MUST be used for a variable/storage location in Telugu diagnostics. Do not use చరరాశి or పేరు to mean a variable.
4. A diagnostic MUST identify the primary source span whenever a source span exists. A span consists of file, start line/column, and end line/column.
5. Message templates below are exact. `{name}`, `{type}`, `{value}`, `{path}`, `{expected}`, and similar items are substituted with source text or a Telugu-rendered value. Do not translate identifiers or literal source fragments.
6. The implementation MUST NOT silently replace an error with a generic English message.
7. A diagnostic may include a secondary note, but that note MUST also be in Telugu.
8. One root cause should normally produce one primary error. Avoid cascades caused only by continuing after an invalid construct.
9. Error codes MUST never be reused for a different condition. Retired codes remain reserved.
10. The catalogue is exhaustive for the Version 1 language features defined by `LANGUAGE_SPEC.md` and `STANDARD_LIBRARY.md`. Features explicitly marked as future work do not require Version 1 diagnostics until implemented.

### 1.1 Required display format

```text
ఫైలు:పంక్తి:కాలమ్: లోపం[BLxxxx]: తెలుగు సందేశం
```

Example:

```text
main.babu:4:9: లోపం[BL3001]: 'count' స్థానం ఇప్పటికే ప్రకటించబడింది.
```

If a source file is unavailable, omit the location prefix but retain the code and Telugu message. Internal errors MUST never expose a C++ exception dump or stack trace by default.

### 1.2 Severity

- `లోపం`: compilation or execution cannot continue correctly.
- `హెచ్చరిక`: execution may continue, but the source likely contains a mistake.
- `సమాచారం`: optional informational note. Version 1 does not require informational diagnostics.

### 1.3 Code ranges

| Range | Area |
|---|---|
| BL1xxx | Lexical analysis |
| BL2xxx | Syntax and parsing |
| BL3xxx | Names, declarations, and scope |
| BL4xxx | Types and conversions |
| BL5xxx | Control flow and functions |
| BL6xxx | Runtime and values |
| BL7xxx | Standard library and files |
| BL9xxx | CLI and internal implementation failures |
| BLWxxx | Warnings |

## 2. Lexical diagnostics — BL1xxx

| Code | Exact Telugu message | Trigger |
|---|---|---|
| BL1001 | గుర్తించలేని అక్షరం `{character}` ఉంది. | Character cannot begin or continue any token. |
| BL1002 | సంఖ్యా స్థిరాంకం `{literal}` సరైన రూపంలో లేదు. | Malformed numeric literal, including invalid digit placement. |
| BL1003 | అక్షర స్థిరాంకం మూసివేయబడలేదు. | Character literal reaches line end or EOF without closing quote. |
| BL1004 | పద స్థిరాంకం మూసివేయబడలేదు. | String literal reaches EOF without closing quote. |
| BL1005 | తప్పించు క్రమం `\\{sequence}` చెల్లదు. | Unknown escape sequence. |
| BL1006 | యూనికోడ్ అక్షర క్రమం చెల్లదు. | Invalid Unicode escape or invalid scalar value. |
| BL1007 | వ్యాఖ్య ముగింపు గుర్తు `*/` కనబడలేదు. | Block comment reaches EOF without terminator. |
| BL1008 | సంఖ్యా స్థిరాంకం `{literal}` అనుమతించిన పరిమితిని మించింది. | Integer literal cannot fit in `ankhe`. |
| BL1009 | అక్షర స్థిరాంకంలో ఒక యూనికోడ్ అక్షరం మాత్రమే ఉండాలి. | `akshar` literal contains zero or multiple Unicode scalar values. |
| BL1010 | ఫైలు UTF-8 రూపంలో లేదు లేదా దానిలో చెల్లని UTF-8 క్రమం ఉంది. | Source is not valid UTF-8. |
| BL1011 | సంఖ్యలో దశాంశ బిందువు తర్వాత అంకె ఉండాలి. | Decimal point is not followed by a digit. |
| BL1012 | సంఖ్యా స్థిరాంకంలో అంకెల మధ్య అనుమతించని గుర్తు ఉంది. | Invalid underscore or separator placement. |

## 3. Syntax diagnostics — BL2xxx

| Code | Exact Telugu message | Trigger |
|---|---|---|
| BL2001 | `{token}` స్థానంలో `{expected}` రావాలి. | Parser expected a token and found another. |
| BL2002 | ప్రకటన చివర `;` గుర్తు అవసరం. | Statement terminator missing. |
| BL2003 | `{opening}` కు సరిపడే `{closing}` గుర్తు లేదు. | Missing closing delimiter. |
| BL2004 | ఈ స్థానంలో `{token}` ఉపయోగించలేరు. | Token is syntactically invalid in current grammar position. |
| BL2005 | ఖాళీ కాని వ్యక్తీకరణ అవసరం. | Required expression is absent. |
| BL2006 | బ్లాక్ ప్రారంభానికి `{` గుర్తు అవసరం. | Block body is missing its opening brace. |
| BL2007 | ఈ ప్రకటన తర్వాత అదనపు టోకెన్లు ఉన్నాయి. | Unexpected tokens after a complete top-level construct or expression. |
| BL2008 | `aite` ప్రకటనకు షరతు కుండలీకరణాల్లో ఉండాలి. | `aite` condition lacks required parentheses. |
| BL2009 | `ennuko` ప్రకటనలో `sandarbham` తర్వాత స్థిరాంక విలువ అవసరం. | Case label is not a constant expression. |
| BL2010 | `ennuko` ప్రకటనలో `sandarbham` లేదా `saadharanam` అవసరం. | Invalid switch arm label. |
| BL2011 | `kriya` ప్రకటనలో ఫంక్షన్ పేరు అవసరం. | Function declaration lacks identifier. |
| BL2012 | ఫంక్షన్ పరామితుల జాబితా మూసివేయబడలేదు. | Missing `)` in parameter list. |
| BL2013 | `prati` ప్రకటనలో మూడు భాగాలను `;` గుర్తులతో వేరు చేయాలి. | Malformed C-style for header. |
| BL2014 | `cheyi` బ్లాక్ తర్వాత `unnanta_varaku` షరతు అవసరం. | Malformed do-while statement. |
| BL2015 | ఖాళీ సూచిక కుండలీకరణం అనుమతించబడదు. | Array index expression missing. |
| BL2016 | ఒకే ప్రకటనలో అదనపు `,` గుర్తు ఉంది. | Malformed comma-separated declaration or argument list. |
| BL2017 | వ్యక్తీకరణలో ఆపరేటర్‌కు కుడివైపు విలువ అవసరం. | Missing right operand. |
| BL2018 | వ్యక్తీకరణలో ఆపరేటర్‌కు ఎడమవైపు విలువ అవసరం. | Missing left operand. |
| BL2019 | `ivvu` తర్వాత విలువ ఉండకూడదు లేదా ఉండాలి; ఫంక్షన్ తిరుగు రకాన్ని పరిశీలించండి. | Return statement shape does not match function return type; semantic pass should normally issue BL500x instead. |
| BL2020 | ఈ భాషా సంచికలో ఈ నిర్మాణం ఇంకా అందుబాటులో లేదు. | Recognized reserved construct not supported in Version 1. |

## 4. Declarations, names, and scope — BL3xxx

| Code | Exact Telugu message | Trigger |
|---|---|---|
| BL3001 | `{name}` స్థానం ఇప్పటికే ప్రకటించబడింది. | Duplicate declaration in the same scope. |
| BL3002 | `{name}` అనే స్థానం ప్రకటించబడలేదు. | Identifier lookup fails. |
| BL3003 | `stiram` స్థానానికి ప్రారంభ విలువ తప్పనిసరిగా ఇవ్వాలి. | Constant declaration has no initializer. |
| BL3004 | `{name}` స్థానం ఇప్పటికే ప్రకటించిన తర్వాత మళ్లీ ప్రకటించలేరు. | Redeclaration prohibited in same scope. Use BL3001 as canonical; this code is reserved for future shadowing-specific cases. |
| BL3005 | ఈ స్థానంలో `{name}` అనే గుర్తింపును ప్రకటించలేరు. | Reserved keyword used as identifier. |
| BL3006 | `{name}` స్థానం ఈ పరిధిలో అందుబాటులో లేదు. | Name exists outside the current lexical scope or is not visible. |
| BL3007 | ఈ ప్రకటనకు రకం పేరు అవసరం. | Explicit type missing where required. |
| BL3008 | `{name}` స్థానం యొక్క విలువను మార్చలేరు; ఇది `stiram` గా ప్రకటించబడింది. | Assignment to constant. |
| BL3009 | `{name}` స్థానానికి ప్రారంభ విలువ ఇప్పటికే ఉంది. | Duplicate initializer or invalid repeated initialization. |
| BL3010 | ఒకే పరిధిలో `{name}` అనే ఫంక్షన్‌ను మళ్లీ ప్రకటించలేరు. | Duplicate function declaration where overloading is not supported. |
| BL3011 | `{name}` అనే రకం ఈ పరిధిలో ప్రకటించబడలేదు. | Unknown type name. |
| BL3012 | `{name}` అనే సభ్యుడు ఈ నిర్మాణంలో లేదు. | Unknown member; reserved for future aggregate support. |
| BL3013 | `pampu` ద్వారా బయటకు పంపే పేరు `{name}` ప్రకటించబడలేదు. | Export refers to unknown declaration; module feature is future unless explicitly enabled. |
| BL3014 | ఒకే పేరుతో స్థానిక స్థానం మరియు ఫంక్షన్‌ను ప్రకటించలేరు. | Name collision in same namespace. |

## 5. Type and conversion diagnostics — BL4xxx

| Code | Exact Telugu message | Trigger |
|---|---|---|
| BL4001 | ఈ వ్యక్తీకరణకు `{expected}` రకం అవసరం; కానీ `{actual}` వచ్చింది. | Type mismatch. |
| BL4002 | `{from}` నుంచి `{to}` రకానికి స్వయంచాలక మార్పు అనుమతించబడదు. | Implicit conversion is not defined. |
| BL4003 | `{operator}` ఆపరేటర్‌కు `{type}` రకం సరిపోదు. | Operator does not support operand type. |
| BL4004 | రెండు ఆపరాండ్ల రకాలు ఒకేలా ఉండాలి; `{left}` మరియు `{right}` వచ్చాయి. | Binary operator operands have different types and no defined common type. |
| BL4005 | `aite` షరతు `nijama` రకంలో ఉండాలి. | Condition is not boolean. |
| BL4006 | `{type}` రకానికి `{member}` సభ్యుడు అందుబాటులో లేదు. | Member access invalid. |
| BL4007 | `{type}` రకాన్ని `{target}` రకంగా స్పష్టంగా మార్చే మార్గం లేదు. | Explicit conversion is unsupported. |
| BL4008 | `khaali` విలువను వ్యక్తీకరణలో ఉపయోగించలేరు. | Void expression used as a value. |
| BL4009 | `sunyam` విలువను ఈ రకానికి కేటాయించలేరు. | Null literal used where no nullable/reference type is defined. |
| BL4010 | `{type}` రకానికి `{operator}` ఆపరేటర్ నిర్వచించబడలేదు. | Invalid unary operator. |
| BL4011 | పోలిక ఆపరేటర్‌కు సరిపడే రకాలు అవసరం. | Invalid comparison operand types. |
| BL4012 | ఈ రకానికి సూచిక ద్వారా విలువను పొందలేరు. | Indexing a non-array value. |
| BL4013 | శ్రేణిలోని ప్రతి అంశం ఒకే రకానికి చెందినదై ఉండాలి. | Array literal contains incompatible element types. |
| BL4014 | శ్రేణి సూచిక `ankhe` రకంలో ఉండాలి. | Non-integer array index. |
| BL4015 | `chupi` కు మద్దతు ఉన్న విలువ రకం ఇవ్వాలి. | Output argument has unsupported/unprintable type. |
| BL4016 | `ivvu` విలువ రకం `{expected}` కావాలి; `{actual}` వచ్చింది. | Return expression type mismatch. |
| BL4017 | `khaali` ఫంక్షన్ నుంచి విలువను తిరిగి ఇవ్వలేరు. | Value returned from void function. |
| BL4018 | `{name}` ఫంక్షన్ నుంచి `{expected}` రకం విలువ తప్పనిసరిగా తిరిగి ఇవ్వాలి. | Non-void function return path has no value. |
| BL4019 | ఈ ఆపరేషన్‌లో `nijama` మరియు `nijama` రకాలు మాత్రమే అనుమతించబడతాయి. | Logical operator used with non-boolean operands. |
| BL4020 | ఈ ఆపరేషన్‌లో సంఖ్యా రకం అవసరం. | Arithmetic operator used with non-numeric type. |

## 6. Control flow and functions — BL5xxx

| Code | Exact Telugu message | Trigger |
|---|---|---|
| BL5001 | `ivvu` ప్రకటన ఫంక్షన్ వెలుపల ఉపయోగించబడింది. | Return outside function. |
| BL5002 | `aapu` ప్రకటన లూప్ లేదా `ennuko` లోపల మాత్రమే ఉపయోగించాలి. | Break outside loop/switch. |
| BL5003 | `konasaagu` ప్రకటన లూప్ లోపల మాత్రమే ఉపయోగించాలి. | Continue outside loop. |
| BL5004 | ఫంక్షన్ `{name}` కు `{count}` పరామితులు అవసరం; `{actual}` ఇచ్చారు. | Wrong argument count. |
| BL5005 | `{name}` ఫంక్షన్ నిర్వచించబడలేదు. | Function call target not found. |
| BL5006 | `{name}` ఫంక్షన్‌కు `{index}` వ పరామితి రకం `{expected}` కావాలి; `{actual}` వచ్చింది. | Argument type mismatch. |
| BL5007 | `{name}` ఫంక్షన్‌కు తిరుగు రకం ప్రకటించబడలేదు. | Function signature incomplete. |
| BL5008 | ఫంక్షన్ `{name}` తన ప్రతి మార్గంలో విలువను తిరిగి ఇవ్వాలి. | Not all control paths return a value. |
| BL5009 | ఫంక్షన్ `{name}` ను తన నిర్వచనం పూర్తయ్యే ముందు ఈ సందర్భంలో పిలవలేరు. | Invalid call/definition ordering under chosen declaration rules. |
| BL5010 | `saadharanam` ఒకే `ennuko` ప్రకటనలో ఒక్కసారి మాత్రమే ఉండాలి. | Duplicate default arm. |
| BL5011 | `sandarbham` విలువలు ఒకే `ennuko` ప్రకటనలో పునరావృతం కాకూడదు. | Duplicate case value. |
| BL5012 | `ivvu` తర్వాతి ప్రకటనలు అమలులోకి రావు. | Unreachable code warning promoted only if strict mode requests; use BLW001 instead in normal mode. |
| BL5013 | లూప్‌లోని షరతు `nijama` రకంలో ఉండాలి. | Loop condition is not boolean. |
| BL5014 | `prati` లూప్‌లో ప్రారంభ భాగం, షరతు, మార్పు భాగాల క్రమం చెల్లదు. | Malformed loop clause semantics. |

## 7. Runtime diagnostics — BL6xxx

| Code | Exact Telugu message | Trigger |
|---|---|---|
| BL6001 | సున్నాతో భాగించలేరు. | Integer or floating division by zero. |
| BL6002 | గణన ఫలితం `ankhe` పరిమితిని మించింది. | Checked integer arithmetic overflow. |
| BL6003 | శ్రేణి సూచిక `{index}` పరిమితికి బయట ఉంది; పొడవు `{length}`. | Index less than zero or greater than/equal to length. |
| BL6004 | `{name}` స్థానం ప్రారంభించబడకముందే చదవబడింది. | Read of uninitialized local. |
| BL6005 | ఈ గణనకు చెల్లుబాటు అయ్యే సంఖ్యా ఫలితం రాలేదు. | Invalid floating-point result where runtime policy rejects it. |
| BL6006 | ఫంక్షన్ పిలుపుల గరిష్ఠ లోతు దాటింది. | Recursion/call stack limit exceeded. |
| BL6007 | అమలుకు అవసరమైన మెమరీ అందుబాటులో లేదు. | Allocation failure. |
| BL6008 | ఈ విలువను ఈ సందర్భంలో ఉపయోగించలేరు. | Invalid runtime value state. |
| BL6009 | శ్రేణి పొడవు అనుమతించిన పరిమితిని మించింది. | Array allocation exceeds implementation-defined documented limit. |
| BL6010 | అమలు సమయం పరిమితి ముగిసింది. | Execution timeout, if configured. |
| BL6011 | `ankhe` గణనలో మిగులు లేదా భాగఫలం చెల్లని స్థితికి చేరింది. | Invalid integer arithmetic edge case. |
| BL6012 | అంతర్గత విలువ రకం సరిపోలలేదు; అమలును నిలిపివేశారు. | Runtime type invariant violation. |

## 8. Standard library and file diagnostics — BL7xxx

| Code | Exact Telugu message | Trigger |
|---|---|---|
| BL7001 | ఫైలు `{path}` తెరవలేకపోయారు. | Source or requested file cannot be opened. |
| BL7002 | ఫైలు `{path}` చదవలేకపోయారు. | Read failure. |
| BL7003 | ఫైలు `{path}` లో UTF-8 పాఠ్యం చెల్లదు. | Invalid UTF-8 input. |
| BL7004 | `{value}` ను `ankhe` సంఖ్యగా మార్చలేకపోయారు. | `to_ankhe` parse failure. |
| BL7005 | `{value}` ను `baagam` సంఖ్యగా మార్చలేకపోయారు. | `to_baagam` parse failure. |
| BL7006 | `read_line` కు ఇన్‌పుట్ అందుబాటులో లేదు. | Input stream failure. |
| BL7007 | `chupi` కు ఇచ్చిన వాదనలలో ఒకదాన్ని ముద్రించలేకపోయారు. | Output conversion failure. |
| BL7008 | ఈ ప్రోగ్రామ్‌కు అవసరమైన మాడ్యూల్ `{name}` కనబడలేదు. | Import/module lookup failure, when modules are enabled. |
| BL7009 | మాడ్యూల్ `{name}` లో `{symbol}` అనే ఎగుమతి లేదు. | Imported symbol missing. |
| BL7010 | మాడ్యూల్ `{name}` ను మళ్లీ మళ్లీ దిగుమతి చేయడం వల్ల చక్రాకార ఆధారపడటం ఏర్పడింది. | Cyclic module dependency. |

## 9. CLI and internal diagnostics — BL9xxx

| Code | Exact Telugu message | Trigger |
|---|---|---|
| BL9001 | తెలియని కమాండ్ ఎంపిక `{option}`. | Unknown CLI option. |
| BL9002 | `{option}` ఎంపికకు విలువ ఇవ్వాలి. | Missing option argument. |
| BL9003 | అమలు చేయడానికి మూల ఫైలు ఇవ్వాలి. | No input file supplied to run/check command. |
| BL9004 | `{path}` అనే మూల ఫైలు కనబడలేదు. | Input file does not exist. |
| BL9005 | `{path}` ఒక సాధారణ ఫైలు కాదు. | Input path is not a regular file. |
| BL9006 | ఈ భాషా సంచికకు ఫైలు సంచిక `{version}` అనుకూలం కాదు. | Unsupported source language version declaration. |
| BL9007 | అంతర్గత లోపం సంభవించింది. దయచేసి ఈ లోప సూచికను నమోదు చేయండి: `{incident}`. | Unexpected implementation failure. |
| BL9008 | ఈ ఆదేశానికి `{command}` అనుమతించబడదు. | Option incompatible with command. |
| BL9009 | నివేదిక ఫైలును `{path}` వద్ద రాయలేకపోయారు. | Diagnostic/report output write failure. |
| BL9010 | అమలు ప్రారంభించడానికి ముందు లోపాలను సరిచేయాలి. | Run requested while compilation/validation failed. |

## 10. Warnings — BLWxxx

| Code | Exact Telugu message | Trigger |
|---|---|---|
| BLW001 | `ivvu` తర్వాతి కోడ్ అమలులోకి రాదు. | Unreachable statement after unconditional return. |
| BLW002 | `{name}` స్థానం ప్రకటించబడింది కానీ ఉపయోగించబడలేదు. | Unused local declaration. |
| BLW003 | ఈ మార్పిడి వల్ల విలువలో ఖచ్చితత్వం తగ్గవచ్చు. | Explicit narrowing conversion. |
| BLW004 | ఈ లూప్ ముగియకపోవచ్చని గుర్తించబడింది. | Static heuristic detects likely infinite loop; never issue as a guaranteed fact. |
| BLW005 | ఈ పేరు భవిష్యత్ సంచికలో భాషా పదంగా ఉపయోగించబడవచ్చు. | Optional warning for reserved future keywords; do not issue for current reserved keywords. |

## 11. Error recovery and implementation requirements

- Lexer and parser MUST continue where safe, but must not emit a cascade of duplicate diagnostics for one malformed token.
- Diagnostics MUST be deterministic: same source, language version, and CLI options produce the same diagnostics in the same order.
- Sort diagnostics by source start position, then by code.
- The implementation MUST preserve the original source spelling for identifiers and literals in message substitutions.
- If a source location is synthetic, use the nearest meaningful source span.
- A diagnostic code listed as reserved MUST not be emitted until its documented condition exists.
- Tests MUST assert the code and exact Telugu message, not merely that “an error occurred”.
- Unicode display columns are counted in Unicode scalar values, not UTF-8 bytes. Tabs advance to the next 4-column boundary.
- Do not localize stable codes, command names, source identifiers, or literal source text. Localize every explanatory sentence.

## 12. Version 1 diagnostic coverage checklist

A Version 1 implementation is not conformant unless tests cover:
- invalid characters, malformed numbers, strings, chars, escapes, comments, and UTF-8;
- missing tokens, delimiters, semicolons, and expressions;
- duplicate/unknown names, scope visibility, and constant reassignment;
- all invalid type/operator/conversion cases;
- invalid return, break, continue, argument count, and argument type;
- division by zero, overflow, uninitialized reads, and array bounds;
- file, input, output, and conversion failures;
- unknown CLI options, missing paths, and internal failure handling.
