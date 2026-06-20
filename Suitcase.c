#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <stdint.h>

void get_items(void *suitcase, int *indices, int num_indices)
{
    char *buf = (char *)suitcase;
    int itemi = *(int *)buf;
    buf = buf + sizeof(int);
    int *off = (int *)buf;
    buf = buf + itemi * sizeof(int);
    char *data = buf;
    for (int i = 0; i < num_indices; i++) {
        int indx = indices[i];
        char  *item = data + off[indx];
        int tip = (unsigned char)item[0];
        item++;
        if (tip == 1){
            printf("%c\n", item[0]);
        } else if(tip==2){ 
        int v=*(int *)item;
            printf("%d\n",v);

        } else if (tip == 3) { 
            int l=*(int *)item;
            item=item+sizeof(int);
            printf("\"");
            for(int j=0;j<l;j++)
            printf("%c", item[j]);
            printf("\"\n");
        } else {
            int v = *(int *)item;
            item=item+sizeof(int);
            int cifre=(unsigned char)item[0];
            printf("0x");
            for(int j=cifre-1;j>=0;j--){
                int cif=(v>>(j*4)) & 15;
                if(cif<10)
                printf("%d",cif);
                else
                printf("%c",'A'+cif-10);
            }
            printf("\n");
        }
    }
}

int main()
{
    int n;
    scanf("%d", &n);
    int *off = malloc(n * sizeof(int));
    int poz_curenta = 0;
    char *buf = malloc(1);
    for (int i = 0; i < n; i++){
        int tip;
        scanf("%d", &tip);
        off[i] = poz_curenta;
        buf = realloc(buf,poz_curenta + 1 + 256+sizeof(int));
        buf[poz_curenta++] = (char)tip;
        if (tip == 1){
            char c;
            scanf(" %c", &c);
            buf[poz_curenta++] = c;
        } else if (tip == 3){
            int l;
            scanf("%d",&l);
            *(int *)(buf+poz_curenta)=l;
            poz_curenta=poz_curenta+sizeof(int);
            if(l==0){
                char k[4];
                scanf("%s",k);
            } else{
                char *s=malloc(l+3);
                scanf("%s",s);
                int start = (s[0] == '"') ? 1 : 0;
                for(int j=0;j<l;j++)
                buf[poz_curenta++]=s[start+j];
                free(s);
            }
        } else if (tip == 2){
            int v;
            scanf("%d",&v);
            *(int *)(buf + poz_curenta) = v;
            poz_curenta = poz_curenta + sizeof(int);
        }else{
          char hex[20];
          scanf("%s",hex);
          int v=0,numara=0,j=0;
          if(hex[0]=='0' && (hex[1]=='x' || hex[1]=='X'))
          j=2;
          while ((hex[j])){
            char c=hex[j];
            char cu;
            if(c>='a' && c<='z')
            cu=c-32;
            else 
            cu=c;
            v=v*16+(cu>='A' ? cu-'A' + 10 : cu -'0');
            numara++;
            j++;

          }
          *(int *)(buf+poz_curenta)=v;
          poz_curenta=poz_curenta+sizeof(int);
          buf[poz_curenta++]=(char)numara;
          
        }
    }
    int marime_valiza = sizeof(int) + n * sizeof(int) + poz_curenta;
    char *suitcase = malloc(marime_valiza);
    char *s=suitcase;
    *(int *)s = n;
    s= s + sizeof(int);
    for (int i = 0; i < n; i++){
        *(int *)s = off[i];
        s = s + sizeof(int);
    }
    for (int i = 0; i < poz_curenta; i++)
        s[i] = buf[i];
    int num_indices;
    scanf("%d", &num_indices);
    int *indices = malloc(num_indices * sizeof(int));
    for (int i = 0; i < num_indices; i++)
        scanf("%d", &indices[i]);
    get_items(suitcase, indices, num_indices);
    free(buf);
    free(suitcase);
    free(off);
    free(indices);
    return 0;
}
