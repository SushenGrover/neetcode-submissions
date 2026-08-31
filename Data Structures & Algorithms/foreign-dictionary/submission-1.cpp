class Solution {
public:
    string foreignDictionary(vector<string>& words) {
        int n=words.size();
        unordered_map<char,vector<char>> adj;
        unordered_map<char,int> indegree;
        for(string& s:words){
            for(char c:s){
                adj[c]={};
                indegree[c]=0;
            }
        }
        for(int k=1;k<n;k++){
            string s1=words[k-1];
            string s2=words[k];
            int n1=s1.length();
            int n2=s2.length();
            int i=0, j=0;
            pair<char,char> p={'.','.'};
            while(i<n1 && j<n2){
                if(s1[i]==s2[j]){
                    i++;
                    j++;
                }
                else{
                    p={s1[i],s2[j]};
                    break;
                }
            }
            if(i!=n1 && j==n2) return "";
            else if(i==n1 && j!=n2) continue;
            else{
                indegree[p.second]++;
                adj[p.first].push_back(p.second);
            }
        }

        string ans="";
        queue<char> q;
        
        for(char c='a';c<='z';c++) if(indegree.find(c)!=indegree.end() && indegree[c]==0) q.push(c);
        
        while(!q.empty()){
            char u=q.front();
            q.pop();
            ans+=u;
            for(char v:adj[u]){
                indegree[v]--;
                if(indegree[v]==0) q.push(v);
            }
        }

        for(char c='a';c<='z';c++) if(indegree.find(c)!=indegree.end() && indegree[c]!=0) return "";

        return ans;
    }
};
