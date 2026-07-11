import sys
import re
import os

def transpile(bas_path, c_path):
    with open(bas_path, 'r', encoding='utf-8', errors='ignore') as f:
        lines = f.readlines()
        
    c_lines = []
    c_lines.append("#include \"compat.h\"\n")
    c_lines.append("#include <stdio.h>\n")
    c_lines.append("#include <stdlib.h>\n")
    c_lines.append("#include <string.h>\n\n")
    c_lines.append("int main() {\n")
    c_lines.append("    gw_randomize(); // Initialize random seed\n")
    
    for line in lines:
        line = line.strip()
        if not line: continue
        
        # Extract line number and statement
        match = re.match(r'^(\d+)\s+(.*)', line)
        if match:
            line_num = match.group(1)
            stmt = match.group(2)
            c_lines.append(f"line_{line_num}:\n")
            
            # Crude conversions
            if stmt.startswith("REM") or stmt.startswith("'"):
                c_lines.append(f"    // {stmt}\n")
            elif stmt.upper().startswith("CLS"):
                c_lines.append("    gw_cls();\n")
            elif stmt.upper().startswith("GOTO"):
                target = stmt.split()[1]
                c_lines.append(f"    goto line_{target};\n")
            elif stmt.upper().startswith("PRINT"):
                msg = stmt[5:].strip()
                if msg.startswith('"') and msg.endswith('"'):
                    c_lines.append(f"    printf(\"%s\\n\", {msg});\n")
                else:
                    c_lines.append(f"    // TODO PRINT: {msg}\n")
            elif stmt.upper().startswith("LOCATE"):
                args = stmt[6:].strip().split(',')
                if len(args) == 2:
                    c_lines.append(f"    gw_locate({args[0].strip()}, {args[1].strip()});\n")
            else:
                c_lines.append(f"    // UNTRANSLATED: {stmt}\n")
        else:
            c_lines.append(f"    // {line}\n")
            
    c_lines.append("    return 0;\n")
    c_lines.append("}\n")
    
    with open(c_path, 'w', encoding='utf-8') as f:
        f.writelines(c_lines)

if __name__ == "__main__":
    bas_file = sys.argv[1]
    c_file = sys.argv[2]
    transpile(bas_file, c_file)
    print(f"Crude transpilation of {bas_file} complete.")
