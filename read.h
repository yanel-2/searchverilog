//
// Created by 23150 on 25-7-23.
//

#ifndef READ_H
#define READ_H
#include <cstdio>
#include <fstream>
#include <string>
#include <iostream>
#include <sstream>
#include <set>
#include <vector>
#include <map>
#define check_word(word) word>='a'&&word<='z'||word>='A'&&word<='Z'||word>='0'&&word<='9'||word=='_'||word=='['||word==']'
#define copy(sentence,word,start,end) for(int z=start;z<=end;z++){word+=sentence[z];}
#define x (-1)
typedef std::set<std::string> set;
typedef std::map<std::string,std::string> fanout2gate;
typedef std::map<std::string,int> value;
struct mes {
    std::vector<std::string> sig;
    std::vector<int> val;
};
typedef std::vector<mes> meslist;
struct node {
    std::string type;
    std::string name;
    std::vector<std::string> fan;
};
class read {
public:
        std::string filename;
        std::ifstream file;
        std::stringstream buffer;
        std::string content,module_name;
        long long module_start,module_end,input_start,input_end,output_start,output_end,wire_start,wire_end,sentence_start,sentence_end;
        set input_set,output_set,wire_set,module_set,sentence_set,key_set;
        std::map<std::string,node> nodes;
        std::map<std::string,int> constraint;
        fanout2gate f2g;
        std::string cons_name;
        value V;
        std::map<std::string,std::string> s2f;
        void print_key();
        int t;

public:
       explicit  read(const std::string& filename,std::map<std::string ,int>constraint);
        void print();
        void set_point();
        void collect(set& set,int start,int end);
        void key_collect();
        void collect_sentence();
        void parse_sentence();
        void get_fanout2gate();
        void parse_andoror(node n);
        std::string get_type(std::string type);
        void set_constraint(std::map<std::string,int> cons);
        bool check_value(std::string name,std::string father);
        int get_value(std::string name,std::string father);
        void print_ml(meslist ml,std::string name,int value);
        meslist get_mes(std::string namee,int value);
        bool solve(std::string name,std::string father,int flag);
        void get_answer();
};



#endif //READ_H
