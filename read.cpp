//
// Created by 23150 on 25-7-23.
//

#include "read.h"

#include <cassert>


read::read(const std::string &filename, std::map<std::string, int> constraint) {
    file.open(filename);
    if (file.is_open()) {
        // std::cout<<filename<<std::endl;
        buffer << file.rdbuf();
        content = buffer.str();
        set_point();
        collect(module_set, module_start, module_end);
        collect(input_set, input_start, input_end);
        collect(output_set, output_start, output_end);
        collect(wire_set, wire_start, wire_end);
        collect_sentence();
        parse_sentence();
        set_constraint(constraint);
        get_fanout2gate();
        key_collect();
        // print();
    } else {
        std::cout << "cannot open file" << std::endl;
    }
}

bool read::check_value(std::string name, std::string father) {
    if (nodes[f2g[father]].type == "not" || nodes[f2g[father]].type == "inv") {
        if ((V[name] ^ V[father]) == 1) return true;
        return false;
    }
    if ((V[nodes[f2g[father]].fan[1]] == x || V[nodes[f2g[father]].fan[2]] == x)) {
        return true;
    }
    std::string s1, s2;
    s1 = nodes[f2g[father]].fan[1];
    s2 = nodes[f2g[father]].fan[2];
    if (nodes[f2g[father]].type == "and") {
        if (V[father] == (V[s1] & V[s2])) return true;
        return false;
    }
    if (nodes[f2g[father]].type == "or") {
        if (V[father] == (V[s1] | V[s2])) return true;
        return false;
    }
    if (nodes[f2g[father]].type == "nand") {
        if ((V[father] ^ (V[s1] & V[s2])) == 1) return true;
        return false;
    }
    if (nodes[f2g[father]].type == "nor") {
        if ((V[father] ^ (V[s1] | V[s2])) == 1)return true;
        return false;
    }
    if (nodes[f2g[father]].type == "xor") {
        if (V[father] == (V[s1] ^ V[s2]))return true;
        return false;
    }
    if (nodes[f2g[father]].type == "xnor") {
        if (V[father] == (V[s1] == V[s2])) return true;
        return false;
    }
}

void read::print_ml(meslist ml, std::string name, int value) {
    if (!nodes.contains(name)) {
        std::cout << "no gate" << name;
        return;
    }
    for (int i = 0; i < ml.size(); i++) {
        std::cout << name << " " << nodes[name].type << " " << value << std::endl;
        std::cout << "message:" << i << ":" << std::endl;
        for (int j = 0; j < ml[i].sig.size(); j++) {
            std::cout << ml[i].sig[j] << ":" << ml[i].val[j] << std::endl;
        }
    }
}

meslist read::get_mes(std::string namee, int value) {
    std::string name = f2g[namee];
    meslist ml;
    std::string type = nodes[name].type;
    node n = nodes[name];
    mes m;
    for (int i = 0; i < n.fan.size() - 1; i++) {
        m.sig.push_back(n.fan[i + 1]);
    }
    if (type == "and") {
        if (value == 1) {
            m.val.push_back(1);
            m.val.push_back(1);
            ml.push_back(m);
            return ml;
        } else {
            m.val.push_back(1);
            m.val.push_back(0);
            ml.push_back(m);
            m.val.clear();
            m.val.push_back(0);
            m.val.push_back(1);
            ml.push_back(m);
            m.val.clear();
            m.val.push_back(0);
            m.val.push_back(0);
            ml.push_back(m);
            m.val.clear();
            return ml;
        }
    }
    if (type == "or") {
        if (value == 0) {
            m.val.push_back(0);
            m.val.push_back(0);
            ml.push_back(m);
            return ml;
        } else {
            m.val.push_back(1);
            m.val.push_back(0);
            ml.push_back(m);
            m.val.clear();
            m.val.push_back(0);
            m.val.push_back(1);
            ml.push_back(m);
            m.val.clear();
            m.val.push_back(1);
            m.val.push_back(1);
            ml.push_back(m);
            m.val.clear();
        }
    }
    if (type == "not" || type == "inv") {
        if (value == 0) {
            m.val.push_back(1);
            ml.push_back(m);
            return ml;
        } else {
            m.val.push_back(0);
            ml.push_back(m);
            return ml;
        }
    }
    if (type == "nor") {
        if (value == 1) {
            m.val.push_back(0);
            m.val.push_back(0);
            ml.push_back(m);
            return ml;
        } else {
            m.val.push_back(1);
            m.val.push_back(0);
            ml.push_back(m);
            m.val.clear();
            m.val.push_back(0);
            m.val.push_back(1);
            ml.push_back(m);
            m.val.clear();
            m.val.push_back(1);
            m.val.push_back(1);
            ml.push_back(m);
            m.val.clear();
            return ml;
        }
    }
    if (type == "nand") {
        if (value == 0) {
            m.val.push_back(1);
            m.val.push_back(1);
            ml.push_back(m);
            return ml;
        } else {
            m.val.push_back(1);
            m.val.push_back(0);
            ml.push_back(m);
            m.val.clear();
            m.val.push_back(0);
            m.val.push_back(1);
            ml.push_back(m);
            m.val.clear();
            m.val.push_back(0);
            m.val.push_back(0);
            ml.push_back(m);
            m.val.clear();
            return ml;
        }
    }
    if (type == "xor") {
        if (value == 0) {
            m.val.push_back(0);
            m.val.push_back(0);
            ml.push_back(m);
            m.val.clear();
            m.val.push_back(1);
            m.val.push_back(1);
            ml.push_back(m);
            return ml;
        } else {
            m.val.push_back(1);
            m.val.push_back(0);
            ml.push_back(m);
            m.val.clear();
            m.val.push_back(0);
            m.val.push_back(1);
            ml.push_back(m);
            return ml;
        }
    }
    if (type == "xnor") {
        if (value == 1) {
            m.val.push_back(0);
            m.val.push_back(0);
            ml.push_back(m);
            m.val.clear();
            m.val.push_back(1);
            m.val.push_back(1);
            ml.push_back(m);
            m.val.clear();
            return ml;
        } else {
            m.val.push_back(1);
            m.val.push_back(0);
            ml.push_back(m);
            m.val.clear();
            m.val.push_back(0);
            m.val.push_back(1);
            ml.push_back(m);
            m.val.clear();
            return ml;
        }
    }
    return ml;
}

bool read::solve(std::string name, std::string father, int flag) {
    std::cout<<name<<" "<<flag<<std::endl;
    s2f[name] = father;
    if (flag == 0) {
        if (father == "root" && V[nodes[f2g[name]].fan[1]] == x && nodes[f2g[name]].type == "not") {
            return solve(nodes[f2g[name]].fan[1], name, 0);
        }
        if (father == "root" && V[nodes[f2g[name]].fan[1]] == x && V[nodes[f2g[name]].fan[2]] == x) {
            return solve(nodes[f2g[name]].fan[1], name, 0);
        }
        if (input_set.contains(name)) {
            bool f = true;
            if (nodes[f2g[father]].type == "and" && V[father] == 1) {
                V[name] = 1;
                f = check_value(name, father);
                if (f == false) {
                    V[name] = x;
                    return false;
                }
                f = solve(father, s2f[father], 1);
                if (f == false) {
                    V[name] = x;
                    return false;
                } else return true;
            }
            if (nodes[f2g[father]].type == "or" && V[father] == 0) {
                V[name] = 0;
                f = check_value(name, father);
                if (f == false) {
                    V[name] = x;
                    return false;
                }
                f = solve(father, s2f[father], 1);
                if (f == false) {
                    V[name] = x;
                    return false;
                } else return true;
            }
            V[name] = 0;
            f = check_value(name, father);
            if (f == false) {
                V[name] = 1;
                f = check_value(name, father);
            }
            if (f == false) {
                V[name] = x;
                return false;
            }
            f = solve(father, s2f[father], 1);
            if (f == false) {
                V[name] = !V[name];
                f = check_value(name, father);
                if (f == false) {
                    V[name] = x;
                    return false;
                }
                f = solve(father, s2f[father], 1);
                if (f == false) {
                    V[name] = x;
                    return false;
                } else return true;
            }
            return true;
        }
        if (V[nodes[f2g[name]].fan[1]] == x && nodes[f2g[name]].type == "not") {
            V[name] = 0;
            bool f = true;
            f = check_value(name, father);
            if (f == false) {
                V[name] = 1;
                f = check_value(name, father);
            }
            if (f == false) {
                V[name] = x;
                return false;
            }
            f = solve(nodes[f2g[name]].fan[1], name, 0);
            if (f == false) {
                V[name] = !V[name];
                f = check_value(name, father);
                if (f == false) {
                    V[name] = x;
                    return false;
                }
                f = solve(nodes[f2g[name]].fan[1], name, 0);
                if (f == false) {
                    V[name] = x;
                    return false;
                }else return true;
            }
        }
        if (nodes[f2g[name]].type == "not" && V[nodes[f2g[name]].fan[1]] != x) {
            V[name] = 0;
            bool f = true;
            f = check_value(nodes[f2g[name]].fan[1], name);
            if (f) return true;
            if (f == false) {
                V[name] = 1;
                f = check_value(nodes[f2g[name]].fan[1], name);
                if (f == false) {
                    V[name] = x;
                    return false;
                } else return true;
            }
        }
        if (V[nodes[f2g[name]].fan[1]] == x && V[nodes[f2g[name]].fan[2]] == x) {
            bool f = true;
            if (nodes[f2g[father]].type == "and" && V[father] == 1) {
                V[name] = 1;
                f = check_value(name, father);
                if (f == false) {
                    V[name] = x;
                    return false;
                }
                f = solve(nodes[f2g[name]].fan[1], name, 0);
                if (f == false) {
                    V[name] = x;
                    return false;
                } else return true;
            }
            if (nodes[f2g[father]].type == "or" && V[father] == 0) {
                V[name] = 0;
                f = check_value(name, father);
                if (f == false) {
                    V[name] = x;
                    return false;
                }
                f = solve(nodes[f2g[name]].fan[1], name, 0);
                if (f == false) {
                    V[name] = x;
                    return false;
                } else return true;
            }
            V[name] = 0;
            f = check_value(name, father);
            if (f == false) {
                V[name] = 1;
                f = check_value(name, father);
            }
            if (f == false) {
                V[name] = x;
                return false;
            }
            f = solve(nodes[f2g[name]].fan[1], name, 0);
            if (f == false) {
                V[name] = !V[name];
                f = check_value(name, father);
                if (f == false) {
                    V[name] = x;
                    return false;
                }
                f = solve(nodes[f2g[name]].fan[1], name, 0);
                if (f == false) {
                    V[name] = x;
                    return false;
                }
                return true;
            }
            return true;
        }
        if (V[nodes[f2g[name]].fan[1]] == x && V[nodes[f2g[name]].fan[2]] != x) {
            bool f = true;
            if (nodes[f2g[father]].type == "and" && V[father] == 1) {
                V[name] = 1;
                f = check_value(name, father);
                if (f == false) {
                    V[name] = x;
                    return false;
                }
                f = solve(nodes[f2g[name]].fan[1], name, 0);
                if (f == false) {
                    V[name] = x;
                    return false;
                } else return true;
            }
            if (nodes[f2g[father]].type == "or" && V[father] == 0) {
                V[name] = 0;
                f = check_value(name, father);
                if (f == false) {
                    V[name] = x;
                    return false;
                }
                f = solve(nodes[f2g[name]].fan[1], name, 0);
                if (f == false) {
                    V[name] = x;
                    return false;
                } else return true;
            }
            V[name] = 0;
            f = check_value(name, father);
            if (f == false) {
                V[name] = 1;
                f = check_value(name, father);
            }
            if (f == false) {
                V[name] = x;
                return false;
            }
            f = solve(nodes[f2g[name]].fan[1], name, 0);
            if (f == false) {
                V[name] = !V[name];
                f = check_value(name, father);
                if (f == false) {
                    V[name] = x;
                    return false;
                }
                f = solve(nodes[f2g[name]].fan[1], name, 0);
                if (f == false) {
                    V[name] = x;
                    return false;
                }
                return true;
            }
            return true;
        }
        if (V[nodes[f2g[name]].fan[1]] != x && V[nodes[f2g[name]].fan[2]] == x) {
            bool f = true;
            if (nodes[f2g[father]].type == "and" && V[father] == 1) {
                V[name] = 1;
                f = check_value(name, father);
                if (f == false) {
                    V[name] = x;
                    return false;
                }
                f = solve(nodes[f2g[name]].fan[2], name, 0);
                if (f == false) {
                    V[name] = x;
                    return false;
                } else return true;
            }
            if (nodes[f2g[father]].type == "or" && V[father] == 0) {
                V[name] = 0;
                f = check_value(name, father);
                if (f == false) {
                    V[name] = x;
                    return false;
                }
                f = solve(nodes[f2g[name]].fan[2], name, 0);
                if (f == false) {
                    V[name] = x;
                    return false;
                } else return true;
            }
            V[name] = 0;
            f = check_value(name, father);
            if (f == false) {
                V[name] = 1;
                f = check_value(name, father);
            }
            if (f == false) {
                V[name] = x;
                return false;
            }
            f = solve(nodes[f2g[name]].fan[2], name, 0);
            if (f == false) {
                V[name] = !V[name];
                f = check_value(name, father);
                if (f == false) {
                    V[name] = x;
                    return false;
                }
                f = solve(nodes[f2g[name]].fan[2], name, 0);
                if (f == false) {
                    V[name] = x;
                    return false;
                }
                return true;
            }
            return true;
        }
        if (V[nodes[f2g[name]].fan[1]] != x && V[nodes[f2g[name]].fan[2]] != x && V[name] == x) {
            int f = false;
            V[name] = 0;
            if (check_value(name, father)&&check_value(nodes[f2g[name]].fan[1], name) && check_value(nodes[f2g[name]].fan[2], name)) {
                f = true;
            }
            if (f == false) {
                V[name] = 1;
                if (check_value(name, father)&&check_value(nodes[f2g[name]].fan[1], name) && check_value(nodes[f2g[name]].fan[2], name)) {
                    f = true;
                }
            }
            if (f == false) V[name] = x;
            return f;
        }
    } else if (flag == 1) {
        if (father == "root" && V[nodes[f2g[name]].fan[1]] != x && nodes[f2g[name]].type == "not") {
            return true;
        }
        if (father == "root" && V[nodes[f2g[name]].fan[1]] == x && V[nodes[f2g[name]].fan[2]] != x) {
            return solve(nodes[f2g[name]].fan[1], name, 0);
        }
        if (father == "root" && V[nodes[f2g[name]].fan[1]] != x && V[nodes[f2g[name]].fan[2]] == x) {
            return solve(nodes[f2g[name]].fan[2], name, 0);
        }
        if (father == "root" && V[nodes[f2g[name]].fan[1]] != x && V[nodes[f2g[name]].fan[2]] != x) {
            return true;
        }
        if (nodes[f2g[name]].type == "not" && V[nodes[f2g[name]].fan[1]] != x) {
            return solve(father, s2f[father], 1);
        }
        if (V[nodes[f2g[name]].fan[1]] == x && V[nodes[f2g[name]].fan[2]] != x) {
            return solve(nodes[f2g[name]].fan[1], name, 0);
        }
        if (V[nodes[f2g[name]].fan[1]] != x && V[nodes[f2g[name]].fan[2]] == x) {
            std::string son=nodes[f2g[name]].fan[2];
            return solve(son, name, 0);
        }
        if (V[nodes[f2g[name]].fan[1]] != x && V[nodes[f2g[name]].fan[2]] != x) {
            return solve(father, s2f[father], 1);
        }
    }
}

void read::print() {
    // std::cout<<nodes["final"].name<<std::endl;
    // std::cout<<nodes["final"].type<<std::endl;
    // std::cout<<nodes["final"].fan[0]<<std::endl;
    // std::cout<<nodes["final"].fan[1]<<std::endl;
    // std::cout<<nodes["final"].fan[2]<<std::endl;
    // std::cout<<f2g["KeyWire_0_2not"]<<std::endl;
    // for (auto n: nodes) {
    //     if (n.first.find("some_fu") == std::string::npos) {
    //         continue;
    //     }
    //     std::cout << n.first << " ";
    //     std::cout << n.second.type << " ";
    //     for (auto f: n.second.fan) {
    //         std::cout << f << " ";
    //     }
    //     std::cout << std::endl;
    // }
    int i=0;
    for (auto it:constraint) {
        std::cout<<it.first<<" "<<it.second<<std::endl;i++;
    }
    std::cout<<i<<std::endl;
}

void read::collect(set &set, int start, int end) {
    std::string word;
    for (int i = start; i <= end + 1; i++) {
        if (check_word(content[i])) {
            int j = i;
            while (check_word(content[j])) {
                j++;
            }
            for (int k = i; k < j; k++) {
                word += content[k];
            }
            set.insert(word);
            word.clear();
            i = j - 1;
        }
    }
}

void read::collect_sentence() {
    int i = sentence_start;
    std::string word;
    for (; i <= sentence_end; i++) {
        if (check_word(content[i])) {
            int j = i;
            while (content[j] != ';') {
                j++;
            }
            for (int k = i; k < j; k++) {
                word += content[k];
            }
            sentence_set.insert(word);
            word.clear();
            i = j - 1;
        }
    }
}

void read::set_point() {
    int i;
    for (i = 0; i < content.size(); i++) {
        if (content[i] == 'm') {
            break;
        }
    }
    i += 6;
    for (; i < content.size(); i++) {
        if (content[i] != ' ' && content[i] != '\n' && content[i] != '\t') break;
    }
    for (int j = i; j < content.size(); j++) {
        if (content[j] == '(') {
            for (int k = i; k < j; k++) {
                module_name += content[k];
            }
            i = j;
            module_start = j + 1;
            break;
        }
    }
    for (; i < content.size(); i++) {
        if (content[i] == ')') {
            module_end = i - 1;
            break;
        }
    }
    for (; i < content.size(); i++) {
        if (content[i] == 'i') {
            i += 5;
            break;
        }
    }
    for (; i < content.size(); i++) {
        if (content[i] != ' ' && content[i] != '\n' && content[i] != '\t') {
            input_start = i;
            break;
        }
    }
    for (; i < content.size(); i++) {
        if (content[i] == ';') {
            input_end = i - 1;
            break;
        }
    }
    for (; i < content.size(); i++) {
        if (content[i] == 'o') {
            i += 6;
            break;
        }
    }
    for (; i < content.size(); i++) {
        if (content[i] != ' ' && content[i] != '\n' && content[i] != '\t') {
            output_start = i;
            break;
        }
    }
    for (; i < content.size(); i++) {
        if (content[i] == ';') {
            output_end = i - 1;
            break;
        }
    }
    for (; i < content.size(); i++) {
        if (content[i] == 'w') {
            i += 4;
            break;
        }
    }
    for (; i < content.size(); i++) {
        if (content[i] != ' ' && content[i] != '\n' && content[i] != '\t') {
            wire_start = i;
            break;
        }
    }
    for (; i < content.size(); i++) {
        if (content[i] == ';') {
            wire_end = i - 1;
            break;
        }
    }
    i++;
    for (; i < content.size(); i++) {
        if (content[i] != ' ' && content[i] != '\n' && content[i] != '\t') {
            sentence_start = i;
            break;
        }
    }
    for (; i < content.size(); i++) {
        if (content[i] == 'e' && content[i + 1] == 'n' && content[i + 2] == 'd' && content[i + 3] == 'm' && content[
                i + 4] == 'o' && content[i + 5] == 'd' && content[i + 6] == 'u' && content[i + 7] == 'l' && content[
                i + 8] == 'e') {
            sentence_end = i;
            break;
        }
    }
    while (content[sentence_end] != ';') {
        sentence_end--;
    }
}

void read::parse_sentence() {
    for (auto sentence: sentence_set) {
        std::string name;
        std::string type;
        std::vector<std::string> fanin;
        int i = 0, j = 0;
        while (check_word(sentence[j])) {
            j++;
        }
        std::string word;
        copy(sentence, word, i, j-1);
        type = word;
        word.clear();
        i = j;
        while (!(check_word(sentence[i]))) {
            i++;
        }
        j = i;
        while (check_word(sentence[j])) {
            j++;
        }
        copy(sentence, word, i, j-1);
        name = word;
        word.clear();
        i = j;
        while (sentence[i] != '(') i++;
        i++;
        while (i < sentence.size()) {
            while (i < sentence.size() && sentence[i] != '(') {
                i++;
            }
            if (i >= sentence.size()) { break; }
            j = i;
            while (sentence[j] != ')') j++;
            copy(sentence, word, i+1, j-1);
            fanin.push_back(word);
            word.clear();
            i = j;
        }
        node nnode;
        nnode.name = name;
        nnode.fan = fanin;
        nnode.type = get_type(type);
        nodes[name] = nnode;
        type.clear();
        name.clear();
        fanin.clear();
        if (nnode.type == "and" || nnode.type == "or") {
            parse_andoror(nnode);
        }
        if (nnode.type == "nand") {
            node nw = nnode;
            nw.name = nw.name + "nandtoand";
            nw.type = "and";
            nw.fan[0] = nw.fan[0] + "nandtoand";
            nodes.erase(nnode.name);
            nodes[nw.name] = nw;
            node exn;
            exn.name = nnode.name;
            exn.type = "not";
            exn.fan.push_back(nnode.fan[0]);
            exn.fan.push_back(nw.fan[0]);
            nodes[exn.name] = exn;
            parse_andoror(nw);
        }
    }
}

void read::get_fanout2gate() {
    for (auto n: nodes) {
        node t = n.second;
        f2g[t.fan[0]] = t.name;
    }
}

void read::parse_andoror(node n) {
    if (n.fan.size() < 4) return;
    nodes.erase(nodes.find(n.name));
    std::vector<std::string> fan = n.fan;
    node nn;
    int i;
    for (i = 1; i < fan.size() - 2; i++) {
        nn.type.clear();
        nn.name.clear();
        nn.fan.clear();
        nn.type = n.type;
        nn.name = n.name + "name" + std::to_string(i);
        nn.fan.push_back(n.name + "fanout" + std::to_string(i));
        nn.fan.push_back(fan[i]);
        nn.fan.push_back(fan[i + 1]);
        wire_set.insert(nn.fan[0]);
        nodes[nn.name] = nn;
        fan[i + 1] = nn.fan[0];
    }
    nn.type.clear();
    nn.name.clear();
    nn.fan.clear();
    nn.type = n.type;
    nn.name = n.name;
    nn.fan.push_back(n.fan[0]);
    nn.fan.push_back(fan[i]);
    nn.fan.push_back(fan[i + 1]);
    wire_set.insert(nn.fan[0]);
    nodes[nn.name] = nn;
    fan[i + 1] = nn.name;
}

std::string read::get_type(std::string type) {
    std::string t;
    for (int i = 0; i < type.size(); i++) {
        if (type[i] >= 'A' && type[i] <= 'Z') {
            t += type[i] - 'A' + 'a';
        } else t += type[i];
    }
    if (t.find("nand") != std::string::npos) {
        return "nand";
    }
    if (t.find("xnor") != std::string::npos) {
        return "xnor";
    }
    if (t.find("xor") != std::string::npos) {
        return "xor";
    }
    if (t.find("nor") != std::string::npos) {
        return "nor";
    }
    if (t.find("or") != std::string::npos) {
        return "or";
    }
    if (t.find("not") != std::string::npos) {
        return "not";
    }
    if (t.find("and") != std::string::npos) {
        return "and";
    }
    if (t.find("aoi") != std::string::npos) {
        return "aoi";
    }
    if (t.find("inv") != std::string::npos) {
        return "inv";
    }
    if (t.find("oai") != std::string::npos) {
        return "oai";
    }
    if (t.find("mux2") != std::string::npos) {
        return "mux2";
    }
    if (t.find("clkbuf") != std::string::npos) {
        return "uclkbuf";
    }
    if (t.find("buf") != std::string::npos) {
        return "buf";
    }
    return "unkonwn:" + type;
}

void read::key_collect() {
    for (auto n: input_set) {
        if (n.find("keyinput") != std::string::npos) {
            key_set.insert(n);
        }
    }
}

void read::set_constraint(std::map<std::string, int> cons) {
    constraint = cons; //没有处理单个约束但是要取反的情况
    if (cons.size() == 1) {
        for (auto c: cons) {
            cons_name = c.first;
            return;
        }
    }
    cons_name = "finalvalue";
    node nn;
    nn.fan.push_back("finalvalue");
    // for (auto i: constraint)
    for (auto it = constraint.rbegin(); it != constraint.rend(); ++it)
    {
        auto i=*it;
        if (i.second == 1) {
            nn.fan.push_back(i.first);
            continue;
        }
        node n;
        n.name = i.first + "name_not";
        n.type = "not";
        n.fan.push_back(i.first + "not");
        n.fan.push_back(i.first);
        wire_set.insert(n.fan[0]);
        nodes[n.name] = n;
        nn.fan.push_back(n.fan[0]);
    }
    nn.type = "and";
    nn.name = "final";
    nodes[nn.name] = nn;
    output_set.insert(nn.fan[0]);
    if (nn.fan.size() > 3) parse_andoror(nn);
}

void read::get_answer() {
    for (auto &ip: input_set) V[ip] = x;
    for (auto &ip: output_set) V[ip] = x;
    for (auto &ip: wire_set) V[ip] = x;
    V[cons_name] = 1;
    solve(cons_name, "root", 0);
}

void read::print_key() {
    for (auto k: input_set) {
        std::cout << k << ":" << V[k] << std::endl;
    }
}

int get_value(std::string name, std::string father) {
}
