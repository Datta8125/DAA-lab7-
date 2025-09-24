#include <stdio.h>
struct node{
    int weight;
    int price;
};
float value(struct node item){
    return (float)item.price/item.weight;
}
void swap(struct node arr[],int i,int j){
    struct node temp=arr[i];
    arr[i]=arr[j];
    arr[j]=temp;
}
void merging(struct node arr[],int start,int mid,int end){
    struct node newarr[end-start+1];
    int i=start;
    int j=mid+1;
    int k=0;
    while(i<=mid&&j<=end){
        if(value(arr[i])>value(arr[j])){
            newarr[k]=arr[j];
            j++;
        }
        else{
            newarr[k]=arr[i];
            i++;
        }
        k++;
    }
    while(i<=mid){
        newarr[k]=arr[i];
        i++;
        k++;
    }
    while(j<=end){
        newarr[k]=arr[j];
        j++;
        k++;
    }
    for(int k=0;k<end-start+1;k++){
        arr[start+k]=newarr[k];
    }
}
void mergeSort(struct node arr[],int start,int end){
    if(start>=end){
        return;
    }
    int mid=(end+start)/2;
    mergeSort(arr,start,mid);
    mergeSort(arr,mid+1,end);
    merging(arr,start,mid,end);
}
float fractionalKnapsack(struct node arr[],int n,int bagspace){
    mergeSort(arr,0,n-1);
    int i=n-1;
    float totalprice=0;
    while(i>=0&&bagspace>0){
        if(arr[i].weight<=bagspace){
            totalprice=totalprice+arr[i].price;
            bagspace=bagspace-arr[i].weight;
        }
        else{
            float ratio=(float)bagspace/arr[i].weight;
            totalprice=totalprice+arr[i].price*ratio;
            bagspace=0;
        }
        i--;
    }
    return totalprice;
}
int main(){
    printf("Enter the number of elements you want to store\n");
    int n;
    scanf("%d",&n);
    struct node arr[n];
    printf("Enter the weight and price\n");
    for(int i=0;i<n;i++){
        printf("Weight:");
        scanf("%d",&arr[i].weight);
        printf("Price:");
        scanf("%d",&arr[i].price);
    }
    int bagspace;
    printf("enter the capacity of bag\n");
    scanf("%d",&bagspace);
    printf("%f",fractionalKnapsack(arr,n,bagspace));
}
