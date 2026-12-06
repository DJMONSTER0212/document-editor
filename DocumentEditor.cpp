#include<bits/stdc++.h>
using namespace std;

class DocumentEditor{
    private : 
        vector<string> documentElements;
        string renderedDocument;
    
    public: 
        void addText(string text){
            documentElements.push_back(text);
        }
        
        void addImage(string imagePath){
            documentElements.push_back(imagePath);
        }

        // Renders the document by checking the type of each element at runtime
        string renderDocument(){
            if(renderedDocument.empty()){
                string result;
                for(auto element: documentElements){
                    if(element.size() > 4 && (element.substr(element.size() - 4) == ".jpg" || element.substr(element.size() - 4) == ".png")){
                        result += "[Image : " + element + "]" + "\n";
                    } else {
                        result += element + "\n";
                    }
                }
                renderedDocument = result;
            }
            return renderedDocument;
        }

        void saveToFile(){
            ofstream file("document.txt");
            if(file.is_open()){
                file<<renderDocument();
                file.close();
                cout<<"Document saved to document.txt"<<endl;
            } else {
                cout<<"Error : unable to open file "<<endl;
            }
        }
};

int main(){
    DocumentEditor editor;
    editor.addText("Hello world");
    editor.addImage("Picture.jpg");
    editor.addText("Hello my name is DJ ");

    cout<<editor.renderDocument()<<endl;
    editor.saveToFile();
    return 0;
}