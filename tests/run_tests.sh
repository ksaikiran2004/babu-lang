#!/usr/bin/env bash
set -euo pipefail

binary=${1:-./babu}
temporary_directory=$(mktemp -d)
trap 'rm -rf "$temporary_directory"' EXIT
source_file=""
case_number=0

next_source_file() {
    case_number=$((case_number + 1))
    source_file="$temporary_directory/case-$case_number.babu"
}

fail() { printf 'FAIL: %s\n' "$1" >&2; exit 1; }

run_case() {
    local name=$1 source=$2 expected=$3 actual
    next_source_file
    printf '%s\n' "$source" > "$source_file"
    actual=$("$binary" run "$source_file") || fail "$name: interpreter exited with an error"
    actual=${actual//$'\r'/}
    [[ "$actual" == "$expected" ]] || fail "$name: expected '$expected', got '$actual'"
    printf 'PASS: %s\n' "$name"
}

run_file_case() {
    local name=$1 file=$2 expected=$3 actual
    actual=$("$binary" run "$file") || fail "$name: interpreter exited with an error"
    actual=${actual//$'\r'/}
    [[ "$actual" == "$expected" ]] || fail "$name: expected '$expected', got '$actual'"
    printf 'PASS: %s\n' "$name"
}

run_error_case() {
    local name=$1 source=$2 expected=$3 actual
    next_source_file
    printf '%s\n' "$source" > "$source_file"
    if actual=$("$binary" run "$source_file" 2>&1); then
        fail "$name: expected the interpreter to reject the source"
    fi
    actual=${actual//$'\r'/}
    printf '%s\n' "$actual" | grep -Fq -- "$expected" ||
        fail "$name: expected '$expected', got '$actual'"
    printf 'PASS: %s\n' "$name"
}

run_check_error_case() {
    local name=$1 source=$2 expected=$3 actual
    next_source_file
    printf '%s\n' "$source" > "$source_file"
    if actual=$("$binary" check "$source_file" 2>&1); then
        fail "$name: check expected the interpreter to reject the source"
    fi
    actual=${actual//$'\r'/}
    printf '%s\n' "$actual" | grep -Fq -- "$expected" ||
        fail "$name: expected '$expected', got '$actual'"
    printf 'PASS: %s\n' "$name"
}

run_case "V1 output and UTF-8" \
    'chupi("Namaskaram Babu"); chupi("నమస్కారం బాబు");' \
    "$(printf 'Namaskaram Babu\nనమస్కారం బాబు')"

run_case "V1 explicit typed declarations and literals" \
    'ankhe count=3; count=count+4; nijama ready=nijam; akshar letter='\''A'\''; padam greeting="Namaste"; chupi(count,ready,letter,greeting);' \
    '7 nijam A Namaste'

run_case "V1 condition" \
    'ankhe x=0; aite(x==0){x=3;} kakapothe{x=9;} chupi(x);' \
    '3'

run_case "V1 while loop" \
    'ankhe i=0; unnanta_varaku(i<3){i=i+1;} chupi(i);' \
    '3'

run_case "V1 do-while loop" \
    'ankhe i=0; cheyi{i=i+1;} unnanta_varaku(i<3); chupi(i);' \
    '3'

run_case "V1 for loop" \
    'ankhe total=0; prati(ankhe i=0;i<3;i=i+1){total=total+i;} chupi(total);' \
    '3'

run_case "V1 function" \
    'kriya add(ankhe left, ankhe right)->ankhe{ivvu left+right;} chupi(add(7,5));' \
    '12'

run_case "V1 array and bounds" \
    'ankhe[] values=[2,4,6]; values[1]=9; chupi(values.length,values[1]);' \
    '3 9'

run_case "V1 standard library" \
    'padam s="Namaste"; chupi(length(s),substring(s,0,3),contains(s,"mas")); chupi(to_ankhe("42"));' \
    "$(printf '7 Nam nijam\n42')"

run_case "V1 switch and fallthrough" \
    'ankhe x=1; ennuko(x){sandarbham 1:chupi("one");sandarbham 2:chupi("two");aapu;saadharanam:chupi("other");}' \
    "$(printf 'one\ntwo')"

run_case "V1 switch default" \
    'ankhe x=9; ennuko(x){sandarbham 1:chupi("one");aapu;saadharanam:chupi("other");}' \
    'other'

run_case "V1 break and continue" \
    'ankhe i=0; unnanta_varaku(i<3){i=i+1;konasaagu;chupi("bad");} unnanta_varaku(nijam){aapu;} chupi(i);' \
    '3'

run_case "V1 empty array and alias" \
    'ankhe[] empty=[]; ankhe[] a=[1,2]; ankhe[] b=a; b[0]=9; chupi(empty.length,a[0]);' \
    '0 9'

run_case "V1 contextual baagam literal" \
    'baagam x=1.25; chupi(x);' \
    '1.25'

run_case "V1 to_padam" \
    'chupi(to_padam(42),to_padam(nijam),to_padam('\''A'\''));' \
    '42 nijam A'

run_case "V1 static all-path if" \
    'kriya f(nijama x)->ankhe{aite(x){ivvu 1;} kakapothe{ivvu 2;}} chupi(f(abaddham));' \
    '2'

run_case "V1 static all-path switch" \
    'kriya f(ankhe x)->ankhe{ennuko(x){sandarbham 0:ivvu 1;aapu;saadharanam:ivvu 2;}} chupi(f(0));' \
    '1'

run_case "V1 static all-path while" \
    'kriya f()->ankhe{unnanta_varaku(nijam){ivvu 1;}} chupi(f());' \
    '1'

run_case "V1 static all-path do" \
    'kriya f()->ankhe{cheyi{ivvu 1;} unnanta_varaku(abaddham);} chupi(f());' \
    '1'

run_case "V1 static all-path for" \
    'kriya f()->ankhe{prati(ankhe i=0;;){ivvu 1;}} chupi(f());' \
    '1'

run_case "V1 call after function definition" \
    'kriya add(ankhe x, ankhe y)->ankhe{ivvu x+y;} chupi(add(4,5));' \
    '9'

run_case "V1 recursive function call" \
    'kriya fact(ankhe n)->ankhe{aite(n<=1){ivvu 1;} kakapothe{ivvu n*fact(n-1);}} chupi(fact(5));' \
    '120'

run_error_case "call before function definition exact diagnostic" \
    'chupi(f()); kriya f()->ankhe{ivvu 7;}' \
    'లోపం[BL5009]: ఫంక్షన్ `f` ను తన నిర్వచనం పూర్తయ్యే ముందు ఈ సందర్భంలో పిలవలేరు.'

run_error_case "call before definition inside function exact diagnostic" \
    'kriya a()->ankhe{ivvu b();} kriya b()->ankhe{ivvu 7;} chupi(a());' \
    'లోపం[BL5009]: ఫంక్షన్ `b` ను తన నిర్వచనం పూర్తయ్యే ముందు ఈ సందర్భంలో పిలవలేరు.'

run_error_case "undefined function exact diagnostic" \
    'chupi(missing());' \
    'లోపం[BL5005]: `missing` ఫంక్షన్ నిర్వచించబడలేదు.'

run_check_error_case "check invalid syntax exact diagnostic" \
    'chupi("missing semicolon")' \
    'లోపం[BL2002]: ప్రకటన చివర `;` గుర్తు అవసరం.'
run_check_error_case "check invalid type exact diagnostic" \
    'ankhe x="bad";' \
    'లోపం[BL4001]: ఈ వ్యక్తీకరణకు `ankhe` రకం అవసరం; కానీ `padam` వచ్చింది.'
run_check_error_case "check invalid function call exact diagnostic" \
    'kriya f(ankhe x)->ankhe{ivvu x;} chupi(f());' \
    'లోపం[BL5004]: ఫంక్షన్ `f` కు `1` పరామితులు అవసరం; `0` ఇచ్చారు.'
run_check_error_case "check invalid native width exact diagnostic" \
    'game_open(0,600,"check");' \
    'లోపం[BL6008]: ఈ విలువను ఈ సందర్భంలో ఉపయోగించలేరు.'
run_check_error_case "check invalid native key exact diagnostic" \
    'key_down("X");' \
    'లోపం[BL6008]: ఈ విలువను ఈ సందర్భంలో ఉపయోగించలేరు.'
run_check_error_case "check invalid native color exact diagnostic" \
    'clear("#bad");' \
    'లోపం[BL6008]: ఈ విలువను ఈ సందర్భంలో ఉపయోగించలేరు.'
run_check_error_case "check unsupported output type exact diagnostic" \
    'chupi([1,2]);' \
    'లోపం[BL4015]: `chupi` కు మద్దతు ఉన్న విలువ రకం ఇవ్వాలి.'

run_error_case "legacy astiram rejected" 'astiram count=3;' 'BL2020'
run_error_case "legacy fun rejected" 'fun add(ankhe x)->ankhe{ivvu x;}' 'BL2020'
run_error_case "legacy return rejected" 'return 1;' 'BL2020'
run_error_case "legacy pampu return rejected" 'kriya f()->ankhe{pampu 1;}' 'BL2020'
run_error_case "old integer type rejected" 'integer x=1;' 'BL3011'
run_error_case "old float type rejected" 'float x=1.0;' 'BL3011'
run_error_case "old string type rejected" 'string s="x";' 'BL3011'
run_error_case "old inferred declaration rejected" 'count=3;' 'BL3002'
run_error_case "missing semicolon exact diagnostic" 'chupi("missing semicolon")' 'BL2002'
run_error_case "constant reassignment exact diagnostic" 'stiram ankhe answer=42; answer=7;' 'BL3008'
run_error_case "static if missing path exact diagnostic" \
    'kriya f(nijama x)->ankhe{aite(x){ivvu 1;} kakapothe{}}' \
    'లోపం[BL5008]: ఫంక్షన్ `f` తన ప్రతి మార్గంలో విలువను తిరిగి ఇవ్వాలి.'
run_error_case "static switch missing default exact diagnostic" \
    'kriya f(ankhe x)->ankhe{ennuko(x){sandarbham 0:ivvu 1;aapu;}}' \
    'లోపం[BL5008]: ఫంక్షన్ `f` తన ప్రతి మార్గంలో విలువను తిరిగి ఇవ్వాలి.'
run_error_case "static while unknown exact diagnostic" \
    'kriya f(nijama x)->ankhe{unnanta_varaku(x){ivvu 1;}}' \
    'లోపం[BL5008]: ఫంక్షన్ `f` తన ప్రతి మార్గంలో విలువను తిరిగి ఇవ్వాలి.'
run_error_case "static for unknown exact diagnostic" \
    'kriya f(nijama x)->ankhe{prati(ankhe i=0;x;){ivvu 1;}}' \
    'లోపం[BL5008]: ఫంక్షన్ `f` తన ప్రతి మార్గంలో విలువను తిరిగి ఇవ్వాలి.'
run_error_case "static no return exact diagnostic" \
    'kriya f()->ankhe{chupi("x");}' \
    'లోపం[BL5008]: ఫంక్షన్ `f` తన ప్రతి మార్గంలో విలువను తిరిగి ఇవ్వాలి.'
run_error_case "reserved vocabulary exact diagnostic" 'vargam x;' \
    'లోపం[BL2020]: ఈ భాషా సంచికలో ఈ నిర్మాణం ఇంకా అందుబాటులో లేదు.'
run_error_case "reserved width type exact diagnostic" 'akshar8 x;' \
    'లోపం[BL2020]: ఈ భాషా సంచికలో ఈ నిర్మాణం ఇంకా అందుబాటులో లేదు.'
run_error_case "keyword identifier exact diagnostic" 'ankhe ankhe=1;' \
    'లోపం[BL3005]: ఈ స్థానంలో `ankhe` అనే గుర్తింపును ప్రకటించలేరు.'
run_error_case "declaration type mismatch exact diagnostic" 'ankhe x="bad";' \
    'లోపం[BL4001]: ఈ వ్యక్తీకరణకు `ankhe` రకం అవసరం; కానీ `padam` వచ్చింది.'
run_error_case "array homogeneous exact diagnostic" 'ankhe[] values=[1,"bad"];' \
    'లోపం[BL4013]: శ్రేణిలోని ప్రతి అంశం ఒకే రకానికి చెందినదై ఉండాలి.'
run_error_case "array index type exact diagnostic" 'ankhe[] values=[1]; chupi(values["0"]);' \
    'లోపం[BL4014]: శ్రేణి సూచిక `ankhe` రకంలో ఉండాలి.'
run_error_case "array bounds exact diagnostic" 'ankhe[] values=[1,2]; chupi(values[2]);' \
    'లోపం[BL6003]: శ్రేణి సూచిక `2` పరిమితికి బయట ఉంది; పొడవు `2`.'
run_error_case "condition type exact diagnostic" 'aite(1){chupi("bad");}' \
    'లోపం[BL4005]: `aite` షరతు `nijama` రకంలో ఉండాలి.'
run_error_case "loop condition type exact diagnostic" 'unnanta_varaku(1){aapu;}' \
    'లోపం[BL5013]: లూప్‌లోని షరతు `nijama` రకంలో ఉండాలి.'
run_error_case "duplicate switch case exact diagnostic" \
    'ankhe x=1; ennuko(x){sandarbham 1:chupi("one");aapu;sandarbham 1:chupi("again");aapu;}' \
    'లోపం[BL5011]: `sandarbham` విలువలు ఒకే `ennuko` ప్రకటనలో పునరావృతం కాకూడదు.'
run_error_case "duplicate switch default exact diagnostic" \
    'ankhe x=1; ennuko(x){saadharanam:chupi("one");saadharanam:chupi("two");}' \
    'లోపం[BL5010]: `saadharanam` ఒకే `ennuko` ప్రకటనలో ఒక్కసారి మాత్రమే ఉండాలి.'
run_error_case "switch variable label exact diagnostic" \
    'ankhe x=1; ankhe y=1; ennuko(x){sandarbham y:chupi("bad");}' \
    'లోపం[BL2009]: `ennuko` ప్రకటనలో `sandarbham` తర్వాత స్థిరాంక విలువ అవసరం.'
run_error_case "function argument count exact diagnostic" \
    'kriya f(ankhe x)->ankhe{ivvu x;} chupi(f());' \
    'లోపం[BL5004]: ఫంక్షన్ `f` కు `1` పరామితులు అవసరం; `0` ఇచ్చారు.'
run_error_case "function argument type exact diagnostic" \
    'kriya f(ankhe x)->ankhe{ivvu x;} chupi(f("bad"));' \
    'లోపం[BL5006]: `f` ఫంక్షన్‌కు `1` వ పరామితి రకం `ankhe` కావాలి; `padam` వచ్చింది.'
run_error_case "return type mismatch exact diagnostic" \
    'kriya f()->ankhe{ivvu "bad";}' \
    'లోపం[BL4016]: `ivvu` విలువ రకం `ankhe` కావాలి; `padam` వచ్చింది.'
run_error_case "output unsupported exact diagnostic" 'chupi([1,2]);' \
    'లోపం[BL4015]: `chupi` కు మద్దతు ఉన్న విలువ రకం ఇవ్వాలి.'
run_error_case "to_padam unsupported exact diagnostic" 'padam s=to_padam("bad");' \
    'లోపం[BL4015]: `chupi` కు మద్దతు ఉన్న విలువ రకం ఇవ్వాలి.'
run_error_case "to_ankhe malformed exact diagnostic" 'ankhe x=to_ankhe("bad");' \
    'లోపం[BL7004]: `bad` ను `ankhe` సంఖ్యగా మార్చలేకపోయారు.'
run_error_case "to_baagam malformed exact diagnostic" 'baagam x=to_baagam("bad");' \
    'లోపం[BL7005]: `bad` ను `baagam` సంఖ్యగా మార్చలేకపోయారు.'
run_error_case "read_line EOF exact diagnostic" 'padam s=read_line();' \
    'BL7006'
run_error_case "uninitialized exact diagnostic" 'ankhe x; chupi(x);' \
    'లోపం[BL6004]: `x` స్థానం ప్రారంభించబడకముందే చదవబడింది.'
run_error_case "constant initializer exact diagnostic" 'stiram ankhe x;' \
    'లోపం[BL3003]: `stiram` స్థానానికి ప్రారంభ విలువ తప్పనిసరిగా ఇవ్వాలి.'

run_case "native game_next_frame before open" \
    'nijama f=game_next_frame(); chupi(f);' \
    'abaddham'

run_case "native key_down before open" \
    'nijama f=key_down("W"); chupi(f);' \
    'abaddham'

run_error_case "native game_open invalid width" \
    'game_open(0,600,"title");' \
    'లోపం[BL6008]: ఈ విలువను ఈ సందర్భంలో ఉపయోగించలేరు.'

run_error_case "native game_open wrong type" \
    'game_open("800",600,"title");' \
    'లోపం[BL5006]: `game_open` ఫంక్షన్‌కు `1` వ పరామితి రకం `ankhe` కావాలి; `padam` వచ్చింది.'

run_error_case "native game_open wrong count" \
    'game_open(800,600);' \
    'లోపం[BL5004]: ఫంక్షన్ `game_open` కు `3` పరామితులు అవసరం; `2` ఇచ్చారు.'

run_error_case "native clear before open" \
    'clear("#ffffff");' \
    'లోపం[BL6008]: ఈ విలువను ఈ సందర్భంలో ఉపయోగించలేరు.'

run_error_case "native present before open" \
    'present();' \
    'లోపం[BL6008]: ఈ విలువను ఈ సందర్భంలో ఉపయోగించలేరు.'

run_file_case "V1 greeting demo" "$(dirname "$0")/../examples/greeting.babu" 'Namaste Hyderabad'
run_file_case "V1 addition demo" "$(dirname "$0")/../examples/addition.babu" '7 + 5 = 12'

printf 'All V1 upgrade tests passed.\n'
