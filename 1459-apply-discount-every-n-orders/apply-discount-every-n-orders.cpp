class Cashier {
private:
    int n;
    int customerCount;
    double discountMultiplier;
    int priceMap[201] = {0};

public:
    Cashier(int n, int discount, vector<int>& products, vector<int>& prices) {
        this->n = n;
        this->customerCount = 0;
        // Precalculate the multiplier: (100 - discount) / 100.0
        this->discountMultiplier = (100.0 - discount) / 100.0;
        
        for (size_t i = 0; i < products.size(); ++i) {
            priceMap[products[i]] = prices[i];
        }
    }
    
    double getBill(vector<int> product, vector<int> amount) {
        customerCount++;
        double total = 0.0;
        
        for (size_t i = 0; i < product.size(); ++i) {
            total += priceMap[product[i]] * amount[i];
        }
        
        if (customerCount % n == 0) {
            total *= discountMultiplier;
        }
        
        return total;
    }
};