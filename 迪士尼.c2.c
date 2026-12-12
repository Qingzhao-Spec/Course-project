#include <stdio.h>
void showmenu(void);
void showprice(void);
int Age(int born_y, int born_m, int born_d,int play_y, int play_m, int play_d);
int basicprice_type(int y,int m,int d,int is_peak);
int discount_price(int age,double h,int dis,int base_price_type);
int is_leap(int y);
int get_days(int y, int m);
void nextday(int y,int m,int d,int *ny,int *nm,int *nd);
void price(void);

int main()
{
    showmenu();
    int choice;
    printf("请输入您的选项\n");
    while(scanf("%d",&choice)==1){
        switch(choice){
         case 0:
             return 0;
         case 1:
             showprice();
             break;
         case 2:
             price();
             break;
        }
    }
}
void showmenu(void){
    printf("============迪士尼===========\n");
    printf("1.查看票价规则\n");
    printf("2.计算我的票价\n");
    printf("0.退出系统\n");
}
int Age(int born_y, int born_m, int born_d,int play_y, int play_m, int play_d)
{
    int age = play_y - born_y;
    if (play_m < born_m ||(play_m == born_m && play_d < born_d))
        age--;
        return age;
}
int basicprice_type(int y,int m,int d,int is_peak){
    if(m==7||m==8||is_peak==1||(y==2016&&m==6&&d>=16&&d<=30))return 1;
    else return 2;
}
int discount_price(int age,double h,int dis,int base_price_type){
    if(base_price_type==1){
            if(age<65&&h>1.40)return 499;
            else if(age>=65||dis==1||(h>1.0&&h<=1.40))return 375;
            else if(h<=1.0)return 0;
        }
    else {
            if(age<65&&h>1.40)return 370;
            else if(age>=65||dis==1||(h>1.0&&h<=1.40))return 280;
            else if(h<=1.0)return 0;
    }
}
int is_leap(int y){
    return (y % 4 == 0 && y % 100 != 0) || (y % 400 == 0);
}
int get_days(int y, int m) {
    int days[] = {0, 31, 28, 31, 30, 31, 30, 31, 31, 30, 31, 30, 31};
    if (m == 2 && is_leap(y)) return 29;
    return days[m];
}
void nextday(int y,int m,int d,int *ny,int *nm,int *nd){
    d++;
    if (d > get_days(y, m)) {
        d=1;
        m++;
        if (m > 12) {
            m = 1;
            y++;
        }
    }
    *ny = y; *nm = m; *nd = d;
}
void price(void){
    int born_y,born_m,born_d;
    int play_y,play_m,play_d;
    int type,dis;
    int final_price;
    int age;
    double h;
    printf("----------------------门票价格计算----------------------\n");
    printf("\n");
    printf("将为您计算门票价格，请按提示输入相应内容\n");
    printf("\n");
    printf("请输入您的出生日期（年 月 日，如 2008 8 30)：");
    scanf("%d %d %d",&born_y,&born_m,&born_d);
    printf("\n");
    printf("请输入您的身高(米，如 1.8)：");
    scanf("%lf",&h);
    printf("\n");
    printf("请输入您的入园日期(年 月 日，如 2026 11 28)：");
    scanf("%d %d %d",&play_y,&play_m,&play_d);
    printf("\n");
    printf("请输入票的类型(1:单日票；2:二日联票)：");
    scanf("%d",&type);
    printf("\n");
    printf("请问您是否属于残障游客(需要提供残障证明，1:是；2:否)：");
    scanf("%d",&dis);
    printf("\n");
    age=Age(born_y,born_m,born_d,play_y,play_m,play_d);
    if(type==1){
        int is_peak;
        printf("请问您入园当日是否为周末或节假日（1:是；2:否 ）:");
        scanf("%d",&is_peak);
        final_price=discount_price(age,h,dis,basicprice_type(play_y,play_m,play_d,is_peak));
    }
    else if(type==2){
        int is_peak1,is_peak2;
        int play_y2,play_m2,play_d2;
        int price1,price2;
        printf("请问您入园第一日是否为周末或节假日（1:是；2:否）");
        scanf("%d",&is_peak1);
        printf("\n");
        printf("请问您入园第二日是否为周末或节假日（1:是；2:否）:");
        scanf("%d",&is_peak2);
        price1=discount_price(age,h,dis,basicprice_type(play_y,play_m,play_d,is_peak1));
        nextday(play_y,play_m,play_d,&play_y2,&play_m2,&play_d2);
        price2=discount_price(age,h,dis,basicprice_type(play_y2,play_m2,play_d2,is_peak2));
        final_price=(int)(0.95*(price1+price2));
    }
    printf("\n");
    printf("-------------------------最终票价-----------------------\n");
    printf("\n");
    printf("您的门票价格为%d,预祝您玩的开心！",final_price);
}
void showprice(void){
    printf("\n============================票价规则 =========================\n");
    printf("\n");
    printf("【基础票价】 平日: 370元 | 高峰日: 499元 | 盛大开幕期: 499元\n");
    printf("\n");
    printf("【优惠群体】 老人(六十五周岁及以上) \儿童(1.0-1.4m,包括1.4m)\残障(需提供残障证明): 75折\n");
    printf("\n");
    printf("【免票】 婴幼儿 (1.0米及以下):  免票\n");
    printf("\n");
    printf("【两日联票】 连续两日，总价95折\n");
    printf("\n");
    printf("【高峰日判定】 周末、节假日、暑期(7-8月)\n");
    printf("\n");
    printf("=============================================================\n");
}
