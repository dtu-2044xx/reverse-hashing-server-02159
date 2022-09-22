if grep -q "Results: 100.00" tests/output.txt; then
    echo "Success, the program works as intended."
else
    echo "Failure, look in tests/output.txt to see what went wrong."
fi