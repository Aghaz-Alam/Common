int fun3(const int& n){
    int sum=0;
    for(int i=0; i<=n; i++){
        for(int j=1; j<=i; j++){
            sum++;
        }
    }
    return sum;
}