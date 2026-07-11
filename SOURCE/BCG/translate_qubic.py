import re

basic_file = r"C:\Users\rtdos\GitHub\bcg\BCG\test.bas"
out_file = r"C:\Users\rtdos\GitHub\bcg\SOURCE\BCG\test.c"

with open(basic_file, "r") as f:
    lines = f.readlines()

c_code = """#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include "compat.h"

/* QUBIC Translation */
double X[65], L_arr[77];
int M[77][5];
int Y[17];
int Z;
char C_str[256], S_str[256], X_str[256];
int J1, J2, J3, J4, K1, K2, K3, M_val, I1;
int I, J, K, S, XX;
double P, L_val, S_val, A, Q;

int ret_stack[100];
int ret_sp = 0;

int data_ptr = 0;
int data_arr[] = {
1,49,52,4,13,61,64,16,22,39,23,38,26,42,27,43,
1,2,3,4,5,6,7,8,9,10,11,12,13,14,15,16,17,18,19,20,
21,22,23,24,25,26,27,28,29,30,31,32,33,34,35,36,37,38,
39,40,41,42,43,44,45,46,47,48,49,50,51,52,53,54,55,56,
57,58,59,60,61,62,63,64,
1,17,33,49,5,21,37,53,9,25,41,57,13,29,45,61,
2,18,34,50,6,22,38,54,10,26,42,58,14,30,46,62,
3,19,35,51,7,23,39,55,11,27,43,59,15,31,47,63,
4,20,36,52,8,24,40,56,12,28,44,60,16,32,48,64,
1,5,9,13,17,21,25,29,33,37,41,45,49,53,57,61,
2,6,10,14,18,22,26,30,34,38,42,46,50,54,58,62,
3,7,11,15,19,23,27,31,35,39,43,47,51,55,59,63,
4,8,12,16,20,24,28,32,36,40,44,48,52,56,60,64,
1,6,11,16,17,22,27,32,33,38,43,48,49,54,59,64,
13,10,7,4,29,26,23,20,45,42,39,36,61,58,55,52,
1,21,41,61,2,22,42,62,3,23,43,63,4,24,44,64,
49,37,25,13,50,38,26,14,51,39,27,15,52,40,28,16,
1,18,35,52,5,22,39,56,9,26,43,60,13,30,47,64,
49,34,19,4,53,38,23,8,57,42,27,12,61,46,31,16,
1,22,43,64,16,27,38,49,4,23,42,61,13,26,39,52
};

int get_data() { return data_arr[data_ptr++]; }

int main(void) {
    gw_randomize();
"""

for line in lines:
    line = line.strip()
    if not line: continue
    parts = line.split(" ", 1)
    lnum = parts[0]
    rest = parts[1] if len(parts) > 1 else ""
    if int(lnum) >= 2030 and int(lnum) <= 2210: continue
    
    c_code += f"L{lnum}:\n"
    
    stmts = rest.split(":")
    i = 0
    while i < len(stmts):
        stmt = stmts[i].strip()
        i += 1
        if not stmt or stmt.startswith("REM"): continue
        
        if stmt.startswith("PRINT"):
            content = stmt[5:].strip()
            if content.startswith("TAB("):
                m = re.search(r"TAB\((\d+)\);\"([^\"]*)\"", content)
                if m:
                    spaces, text = m.group(1), m.group(2)
                    c_code += f'    printf("%*s%s\\n", {spaces}, "", "{text}");\n'
                elif content.endswith(";"):
                    c_code += f'    printf("%*s", 33, "");\n'
            elif not content:
                c_code += '    printf("\\n");\n'
            elif content.endswith(";"):
                content = content[:-1].strip()
                if content.startswith('"') and content.endswith('"'):
                    c_code += f'    printf("{content[1:-1]}");\n'
                else:
                    c_code += f'    printf("%d ", (int)({content}));\n'
            else:
                if content.startswith('"') and content.endswith('"'):
                    c_code += f'    printf("{content[1:-1]}\\n");\n'
                else:
                    c_code += f'    printf("%d\\n", (int)({content}));\n'
        elif stmt.startswith("INPUT"):
            var = stmt[5:].strip()
            if "$" in var:
                c_code += f'    scanf("%s", {var.replace("$", "_str")});\n'
            else:
                c_code += f'    scanf("%d", &{var});\n'
        elif stmt.startswith("IF"):
            m = re.match(r"IF\s+(.+?)\s+THEN\s+(\d+)", stmt)
            if m:
                cond, targ = m.group(1), m.group(2)
                cond = cond.replace("=", "==").replace("<>","!=").replace("AND", "&&").replace("OR", "||")
                cond = cond.replace("LEFT$(C$,1)", "C_str[0]").replace("LEFT$(S$,1)", "S_str[0]").replace("LEFT$(X$,1)", "X_str[0]")
                cond = cond.replace('"N"', "'N'").replace('"Y"', "'Y'")
                cond = cond.replace("X(M(I,J))", "X[M[I][J]]").replace("L(I)", "L_arr[I]")
                cond = cond.replace("X(Y(Z))", "X[Y[Z]]").replace("X(Q)", "X[Q]")
                cond = cond.replace("O", "0") # Typo in line 2610 IF X(Q)<>O
                cond = cond.replace("1/8", "(1.0/8.0)")
                c_code += f'    if ({cond}) goto L{targ};\n'
        elif stmt.startswith("GOTO"):
            targ = stmt[4:].strip()
            c_code += f'    goto L{targ};\n'
        elif stmt.startswith("GOSUB"):
            targ = stmt[5:].strip()
            c_code += f'    ret_stack[ret_sp++] = {lnum}_{i};\n    goto L{targ};\nL{lnum}_{i}:\n'
        elif stmt.startswith("RETURN"):
            c_code += f'    switch(ret_stack[--ret_sp]) {{\n'
            # We will patch this later in C by manually checking all GOSUBs
            pass
        elif stmt.startswith("FOR"):
            m = re.match(r"FOR\s+(\w+)\s*=\s*(.+?)\s+TO\s+(.+?)(?:\s+STEP\s+(.+))?$", stmt)
            if m:
                var, start, end, step = m.group(1), m.group(2), m.group(3), m.group(4) or "1"
                c_code += f'    {var} = {start};\nL_FOR_{var}:\n'
        elif stmt.startswith("NEXT"):
            var = stmt[4:].strip()
            c_code += f'    {var}++; goto L_FOR_{var};\nL_NEXT_{var}:\n'
            pass
        elif stmt.startswith("LET"):
            var_assign = stmt[3:].strip()
            var_assign = var_assign.replace("M(I,J)", "M[I][J]").replace("M(I,1)", "M[I][1]").replace("M(I,2)", "M[I][2]").replace("M(I,3)", "M[I][3]").replace("M(I,4)", "M[I][4]")
            var_assign = var_assign.replace("X(", "X[").replace("L(", "L_arr[").replace("Y(", "Y[").replace("M(S,1)", "M[S][1]").replace("M(S,2)", "M[S][2]").replace("M(S,3)", "M[S][3]").replace("M(S,4)", "M[S][4]")
            var_assign = var_assign.replace(")", "]").replace("1/8", "(1.0/8.0)")
            var_assign = var_assign.replace("INT", "(int)")
            c_code += f'    {var_assign};\n'
        elif stmt.startswith("READ"):
            var = stmt[4:].strip()
            if "Y(" in var: c_code += f'    Y[I] = get_data();\n'
            if "M(" in var: c_code += f'    M[I][J] = get_data();\n'
        elif stmt.startswith("DIM"):
            pass
        elif stmt.startswith("STOP"):
            c_code += "    exit(0);\n"
        elif stmt.startswith("END"):
            c_code += "    return 0;\n"

c_code += "    return 0;\n}\n"
with open(out_file, "w") as f:
    f.write(c_code)
