#include <bits/stdc++.h>
using namespace std;

class DocumentElement
{
public:
    virtual string render() = 0;
};

class TextElement : public DocumentElement
{
private:
    string text;

public:
    TextElement(string text)
    {
        this->text = text;
    }

    string render() override
    {
        return text;
    }
};

class ImageElement : public DocumentElement
{
private:
    string imagePath;

public:
    ImageElement(string path)
    {
        this->imagePath = path;
    }

    string render() override
    {
        return "[Image : " + imagePath + "]" + "\n";
    }
};

class NewLineElement : public DocumentElement
{
public:
    string render() override
    {
        return "\n";
    }
};

class TabSpaceElement : public DocumentElement
{
public:
    string render() override
    {
        return "\t";
    }
};

class Document
{
private:
    vector<DocumentElement *> documentElements;

public:
    void addElement(DocumentElement *element)
    {
        documentElements.push_back(element);
    }

    string render()
    {
        string res;
        for (auto element : documentElements)
        {
            res += element->render();
        }
        return res;
    }
};

class Persistance
{
public:
    virtual void save(string data) = 0;
};

class FileStorage : public Persistance
{
public:
    void save(string data) override
    {
        ofstream file("document.txt");
        if (file.is_open())
        {
            file << data;
            file.close();
            cout << "Document saved to document.txt" << endl;
        }
        else
        {
            cout << "Error : unable to open file " << endl;
        }
    }
};

class DBStorage : public Persistance
{
public:
    void save(string data) override
    {
        // for DB storage;
    }
};

class DocumentEditor
{
private:
    Document *document;
    Persistance *storage;
    string renderedDocument;

public:
    DocumentEditor(Document *doc, Persistance *db)
    {
        this->document = doc;
        this->storage = db;
    }

    void addText(string text)
    {
        document->addElement(new TextElement(text));
    }

    void addImage(string path)
    {
        document->addElement(new ImageElement(path));
    }

    void addNewLine()
    {
        document->addElement(new NewLineElement());
    }

    void addTabspace()
    {
        document->addElement(new TabSpaceElement());
    }

    string renderDocument()
    {
        if (renderedDocument.empty())
        {
            renderedDocument = document->render();
        }
        return renderedDocument;
    }

    void saveDocument()
    {
        storage->save(renderDocument());
    }
};

int main()
{
    Document *document = new Document();
    Persistance *storage = new FileStorage();

    DocumentEditor *editor = new DocumentEditor(document, storage);

    editor->addText("Hello world!");
    editor->addNewLine();
    editor->addText("Hello I am DJ!");
    editor->addNewLine();
    editor->addTabspace();
    editor->addImage("oivds.jpg");

    cout << editor->renderDocument() << endl;
    editor->saveDocument();

    return 0;
}