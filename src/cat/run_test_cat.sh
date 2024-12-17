#!/bin/bash
cnt_success=0
cnt_fail=0
tests=0
leak=0 

debug(){
    $exec >"test_${tests}_out.txt" 2>&1
    $exec_expect >test_${tests}_expect.txt 2>&1
    diff "test_${tests}_out.txt" "test_${tests}_expect.txt" -y  > "test_${tests}_diff.txt"
    $valgrind_exec $exec $input_file $flags >"test_${tests}_valgrind.txt"  2>&1
    # rm -f "test_${tests}_out.txt" "test_${tests}_expect.txt"
}

check_test_file(){
    if [ -e "test_cat.txt" ] && [ -e "test_grep.txt" ] && [ -e "test_large.txt" ]; then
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
    local exec="./s21_cat $flags $input_files"
    local exec_expect="cat $flags $input_files"
    local valgrind_exec="valgrind --tool=memcheck --leak-check=yes --error-exitcode=1 "
    ((tests++))
    test_output=$($exec)
    expect_output=$($exec_expect)
    $valgrind_exec $exec >/dev/null  2>&1
    vgrnd_exit_code=$?

    if [ "$test_output" == "$expect_output" ] && [ $vgrnd_exit_code != 1 ]; then
        echo "TEST $tests: '"$exec"'.      RESULT: OK."
        ((cnt_success++))
    else
        if [ "$debug" == "-d" ]; then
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

echo "Checking test files..."
check_test_file
echo "Run test..."
run_test  "-b" "$file" $1
run_test  ""   "$file" $1
run_test  "-e" "$file" $1
run_test  "-n" "$file" $1
run_test  "-n" "$long_file" $1
run_test  "-s" "$file" $1
run_test  "-t" "$file" $1
run_test "-b" "$files"  $1
run_test "-n" "$files"  $1
run_test "-n" "$files not_exist_file.txt"  $1
run_test "-e" "$files"  $1
run_test "-s" "$files"  $1
run_test "-t" "$files"  $1
run_test "--number-nonblank" $files  $1
run_test "-E" "$files"  $1
run_test "--number" "$files"  $1
run_test "--squeeze-blank" "$files"  $1
run_test "-Tn"   "$files"  $1
run_test "-bn"   "$files"  $1
run_test "-en"   "$files"  $1
run_test "-sn"   "$files"  $1
run_test "-tn"   "$files"  $1
run_test "-tne"  "$files"  $1
run_test "-stne" "$files"  $1
run_test "-stbe" "$files"  $1

echo "Run $tests tests. SUCCESS: $cnt_success. FAIL: $cnt_fail"
if [ $leak != 0 ]; then
    echo "WARNING!!! Found $leak leak-error memory in tests. Run with flag -d for detail"
fi
