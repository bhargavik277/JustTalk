#include "chat.h"

whatsapp::whatsapp()
{
    start = NULL;
    last = NULL;
    curr = NULL;
}

void whatsapp::insert_mess(message m1)
{
    message *mm = new message;

    mm->id = m1.id;
    mm->sender = m1.sender;
    mm->time1 = m1.time1;
    mm->content = m1.content;
    mm->next = NULL;
    mm->prev = NULL;

    if(start == NULL)
    {
        start = last = curr= mm;
        return;
    }

    last->next = mm;
    mm->prev = last;
    last = mm;
}

void whatsapp::display()
{   
     message *ptr = start;

    while(ptr)
    {
        cout<<"\n-------------------------\n";
        cout<<"ID : "<<ptr->id<<endl;
        cout<<"Sender : "<<ptr->sender<<endl;
        cout<<"Time : "<<ptr->time1<<endl;
        cout<<"Message : "<<ptr->content<<endl;

        ptr = ptr->next;
    }
}

void whatsapp::display_rev()
{
    message *temp = last;

    while(temp)
    {
        cout<<"\n-------------------------\n";
        cout<<"ID : "<<temp->id<<endl;
        cout<<"Sender : "<<temp->sender<<endl;
        cout<<"Time : "<<temp->time1<<endl;
        cout<<"Message : "<<temp->content<<endl;

        temp = temp->prev;
    }
}

void whatsapp::search_mess()
{
    string key;
    cout<<"Enter keyword : ";
    cin.ignore();
    getline(cin,key);

    message *temp = start;

    while(temp)
    {
        if(temp->content.find(key) != string::npos)
        {
            cout<<"\nMessage Found\n";
            cout<<"ID : "<<temp->id<<endl;
            cout<<"Sender : "<<temp->sender<<endl;
            cout<<"Time : "<<temp->time1<<endl;
            cout<<"Message : "<<temp->content<<endl;
            return;
        }

        temp = temp->next;
    }

    cout<<"Message Not Found\n";
}

void whatsapp::edit_mess()
{
    int id;
    string msg;

    cout<<"Enter Message ID : ";
    cin>>id;
    cin.ignore();
    message *temp = start;

    while(temp)
    {
        if(temp->id == id)
        {
            cout<<"Enter New Message : ";
            getline(cin,msg);

            temp->content = msg;

            cout<<"Message Edited\n";
            return;
        }

        temp = temp->next;
    }

    cout<<"Message Not Found\n";
}
void whatsapp::delete_mess()
{
    int id;
    cout<<"Enter Message ID : ";
    cin>>id;
    message *temp = start;

    while(temp)
    {
        if(temp->id == id)
        {
             if(start == last)
            {
                start =  last = NULL;
                delete temp;
                cout<<"Message Deleted \n";
                return;
            }

            if(temp == start)
            {
                start = start->next;
                start->prev = NULL;

                delete temp;
                cout<<"Message Deleted\n";
                return;
            }

            if(temp == last)
            {
                last = last->prev;
                last->next = NULL;

                delete temp;
                cout<<"Message Deleted \n";
                return;
            }
            if(temp == curr)
            {
            if(temp->next != NULL)
                curr = temp->next;
            else
                curr = temp->prev;
            }
            temp->prev->next = temp->next;
            temp->next->prev = temp->prev;

            delete temp;
            cout<<"Message Deleted Successfully\n";
            return;
        }

        temp = temp->next;
    }

    cout<<"Message Not Found\n";
}

void whatsapp::stat()
{
    if(start == NULL)
    {
        cout<<"No Messages\n";
        return;
    }

    int total = 0;

    message *temp = start;

    while(temp)
    {
        total++;
        temp = temp->next;
    }

    cout<<"\n===== CHAT STATISTICS =====\n";
    cout<<"Total Messages : "<<total<<endl;
    cout<<"First Message : "<<start->content<<endl;
    cout<<"Last Message : "<<last->content<<endl;
}
void whatsapp::next_message()
{
    if(!curr)
    {
        cout<<"No Messages\n";
        return;
    }

    if(!curr->next)
    {
        cout<<"the last message.\n";
        return;
    }

    curr = curr->next;

    cout<<"\nCurrent Message\n";
    cout<<"ID : "<<curr->id<<endl;
    cout<<"Sender : "<<curr->sender<<endl;
    cout<<"Time : "<<curr->time1<<endl;
    cout<<"Message : "<<curr->content<<endl;
}
void whatsapp::previous_message()
{
    if(curr == NULL)
    {
        return;
    }

    if(curr->prev == NULL)
    {
        cout<<"the first message.\n";
        return;
    }

    curr = curr->prev;

    cout<<"\nCurrent Message\n";
    cout<<"ID : "<<curr->id<<endl;
    cout<<"Sender : "<<curr->sender<<endl;
    cout<<"Time : "<<curr->time1<<endl;
    cout<<"Message : "<<curr->content<<endl;
}