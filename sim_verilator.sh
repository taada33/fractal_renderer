#command will be as follows:
#sim.sh modulename ""/gui/file

if [ "$1" == "clean" ]; then
    rm -f ./tb/outputs/*
    echo "Cleaned tb/outputs"
    exit 0
fi

name=$1
output=$2

tbname="${name}_tb"
simname="${name}_tb_sim"
dpiname="${name}_dpi"

if [ ! -f tb/${tbname}.sv ]; then
    echo "Error: Invalid testbench name!" >&2
    exit 1
fi

# verilator
verilator --binary --top-module ${tbname} tb/${tbname}.sv tb/scripts/${dpiname}.c rtl/*.sv -Wno-fatal -CFLAGS "$(python3-config --includes)" \
-LDFLAGS "$(python3-config --embed --ldflags)" 2>&1 && "./obj_dir/V${tbname}"


