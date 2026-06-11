#include<bits/stdc++.h>
using namespace std;
class DocumentElement{
    public:
    virtual string  render()=0;
};
class TextElement : public DocumentElement{
    private:
    string text;
    public:
    TextElement(string text)
    {
        this->text=text;
    }
    string render() override
    {
     return text;
    }
};
class ImageElement : public DocumentElement{
    private:
    string path;
    public:
    ImageElement(string path)
    {
        this->path=path;
    }
    string render() override
    {
      return "[Image:"+path+"]";
    } 
};
class NewLineElement :public DocumentElement{
    public :
    string render()override{
        return "\n";
    }
};
class TabSpaceElemet :public DocumentElement{
    public:
    string render() override{
        return "\t";
    }
};
class Document {
    public :
    vector<DocumentElement*>elements;
    void addElement(DocumentElement* element)
    {
        elements.push_back(element);
    }
    string render()
    {
        string result="";
        for(auto element :elements)
        {
            result+=element->render();
        }
        return result;
    }

};

class Persistence{
    public:
       virtual void save(string data)=0;
};
class saveToDB : public Persistence{
    void save(string  data) override
    {
      //save to DB
    }
};
class saveTofile: public Persistence{
    void save(string data) override
    {
       ofstream outFile("document.txt");
       if(outFile)
       {
        outFile<<data;
        outFile.close();
        cout<<"Document saved to document.txt"<<endl;
       }
       else{
        cout<<"Error: Unable to open file for writing:"<<endl;
       }
    }
};
class DocumentEditor{
    public :
    Document*  document;
    Persistence* storage;
    string renderDocument;

    DocumentEditor( Document*document ,Persisitence* storage){
        this->document=document;
        this->storage=storage;
    }
   
     void addText(string Text){
        document->addElement(new TextElement(Text));
     }

     void addImage(string path){
         document->addElement(new ImageElement(path));
     }
     void addNewLine(){
        document->addElement(new NewLineElement());
     }
     void addTabSpace()
     {
        document->addElement(new TabSpaceElemet());
     }
    string caachedDocument()
    {
        if(renderDocument.empty())
        {
            renderDocument=document->render();
        }
        return renderDocument;
    }
   void saveDocument()
   {
    storage->save(renderDocument());
   }

};


int main()
{
    Document* document=new Document();
    Persistence* persistence=new saveTofile();
    DocumentEditor* editor=new DocumentEditor(document , persistence);
    editor->addText("Hello, world!");
    editor->addNewLine();
    editor->addText("This is a real-world document editor example.");
    editor->addNewLine();
    editor->addTabSpace();
    editor->addText("Indented text after a tab space.");
    editor->addNewLine();
    editor->addImage("picture.jpg");
    //Render and display 
    cout<<editor->renderDocument()<<endl;
    editor->saveDocument();
    return 0;
}