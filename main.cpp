#include <iostream>
#include <sstream>
#include <vector>
#include <unistd.h>
#include <sys/wait.h>
using namespace std;

int main(){
    while(true){
        char cwd[1024];
        getcwd(cwd, sizeof(cwd));
        cout << cwd << "/csh$ ";
        string cmd;
        getline(cin, cmd);
        if(cmd == "exit"){
            cout << "\n";
            exit(0);
        }else if(cmd == ""){
            cout << "\n";
        } else{
            vector<string> tokens;//original owner of string that below will point to
            vector<char*> args;//needed for linux based functions (expect c style string)
            //tokenisation
            stringstream ss(cmd);
            string token;
            while(ss >> token){
                tokens.push_back(token);
            }

            for(auto& token : tokens){
                //this drama is because of C and C++ string compatibility issues
                args.push_back(const_cast<char*>(token.c_str()));
            }
            args.push_back(nullptr);
            int status = 0;
            //create a new children process
            pid_t pid = fork();
            if(pid == 0){
                //child process
                execvp(args[0], args.data());
                cerr << "invalid command" << "\n";
                exit(1);
            }else if(pid > 0){
                //parent process
                waitpid(pid, &status,0);

            }else{
                //fork failed
                cerr << "unable to execute give command - failed fork" << "\n";
            }
        }
    }  
    return 0;
}

