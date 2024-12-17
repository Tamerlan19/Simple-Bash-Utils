#!/bin/bash
cnt_success=0
cnt_fail=0
tests=0
leak=0 

debug(){
        $exec >"test_${tests}_out.txt" 2>&1
        $exec_expect >test_${tests}_expect.txt 2>&1
        diff "test_${tests}_out.txt" "test_${tests}_expect.txt" -y  > "test_${tests}_diff.txt"
        $valgrind_exec $exec >"test_${tests}_valgrind.txt"  2>&1
}

check_test_file(){
    if [ -e "test_cat.txt" ] && [ -e "test_grep.txt" ] && [ -e "test_large.txt" ] && [ -e "test_patterns.txt" ]; then
        echo "All test files is exists."
    else
        create_test_file
    fi
}

create_test_file(){
    echo "Create test files..."
    if [ ! -e "test_cat.txt" ]; then
        cat --help >test_cat.txt
        sed -i '3i\
\
\
\
' "test_cat.txt"
    sed -i '7i\
\
\
' "test_cat.txt"
    fi

    if [ ! -e "test_grep.txt" ]; then
        grep --help >test_grep.txt
    fi

    if [ ! -e "test_patterns.txt" ]; then
        echo "number" > test_patterns.txt
        echo "https://[a-zA-Z0-9]*[.][a-zA-Z0-9]*" >> test_patterns.txt
        echo "[a-zA-Z0-9-]*@[a-zA-Z0-9.]*" >> test_patterns.txt

    fi
    
    if [ ! -e "test_large.txt" ]; then
        for ((i=1; i<=1000010; i++)); do
            echo "String number $i" >> "test_large.txt"
        done
    fi
    echo "Complete!"
}

run_test(){
    local input_files=$2
    local flags=$1
    local debug=$3
    local exec="./s21_grep $flags $input_files"
    local exec_expect="grep $flags $input_files"
    local valgrind_exec="valgrind --tool=memcheck --leak-check=yes --error-exitcode=1"
    ((tests++))
    test_output=$($exec)
    expect_output=$($exec_expect)
    $valgrind_exec $exec >/dev/null  2>&1
    vgrnd_exit_code=$?

    if [ "$test_output" == "$expect_output" ] && [ $vgrnd_exit_code != 1 ]; then
        echo "TEST $tests: '"$exec"'.      RESULT: OK."
        ((cnt_success++))
    else
        if [ $debug -eq "-d" ]; then
            debug
        fi
        if [ $vgrnd_exit_code != 1 ]; then
            echo "TEST $tests: '"$exec"'.      RESULT: FAIL. (functional)"
        else
            echo "TEST $tests: '"$exec"'.      RESULT: FAIL. (leak-check)"
            ((leak++))
        fi
        ((cnt_fail++))
    fi

    if [ "$debug" == "-v" ]; then
        debug
    fi
}


if [ "$1" == "-c" ]; then
    create_test_file
    exit
fi

file="test_cat.txt"
files="test_cat.txt test_grep.txt"
long_file="test_large.txt"
patterns_file=test_patterns.txt
echo "Checking test files..."
check_test_file
echo "Run test..."
run_test "fg " "$file" $1
run_test "-e fg " "$file" $1
run_test "-e NG" "$file"$1
run_test "-e NG -i" "$file"$1
run_test "-e NG -v" "$file"$1
run_test "-i fg " "$file" $1
run_test "-ic line" "$file"$1
run_test "-v [en] " "test.txt"  $1
run_test "-i [^foa]g" "$file"$1
run_test "-l [^foa]g" "$files" $1
run_test "-n [^foa]g" "$files" $1
run_test "-n 11111" "$long_file" $1
run_test "-h [^foa]g" "$files" $1
run_test "-o [^foa]g" "$files" $1
run_test "-h [^foa]g" ""$files" not_exist_file.txt" $1
run_test "-s [^foa]g" ""$files" not_exist_file.txt" $1
run_test "-e [^foa]g -f   $patterns_file" "$files" $1
run_test "-o [^foa]g -f   $patterns_file" "$files" $1
run_test "-on [^foa]g -f  $patterns_file" "$files" $1
run_test "-onh [^foa]g -f $patterns_file" "$files" $1
run_test "-iv [^foa]g" "$files" $1
run_test "-in [^foa]g" "$files" $1
run_test "-iv LINE" "$files" $1
echo "Run $tests tests. SUCCESS: $cnt_success. FAIL: $cnt_fail"
if [ $leak != 0 ]; then
    echo "WARNING!!! Found $leak leak-error memory in tests. Run with flag -d for detail"
fi