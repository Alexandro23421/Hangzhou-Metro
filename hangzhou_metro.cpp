
#include <iostream>
#include <vector>
#include <string>
#include <cmath>
#include <map>
#include <queue>
#include <limits>
#include <algorithm>
#include <iomanip>
#include <sstream>
#include <cctype>

// --- 数据结构定义 ---

struct RawStationData {
    std::string name_cn;
    std::string name_en;
    int line_id;
    double lat;      // 仅用于显示/未来扩展，不再参与距离计算
    double lon;      // 仅用于显示/未来扩展，不再参与距离计算
    int order;       // 在线路中的序号
    double cumulative_dist; // 【核心】距离该线路起点的累计运营里程 (单位: 米)
};

class Station {
private:
    std::string Chinese_name;
    std::string English_name;
    int line_id; 
    double latitude;
    double longitude;
    int order_in_line;
    
    struct Neighbor {
        Station* ptr;
        double dist; // 单位: 米
    };
    std::vector<Neighbor> neighbors;

public:
    Station(std::string cn, std::string en, int line, double lat, double lon, int order)
        : Chinese_name(std::move(cn)), English_name(std::move(en)), 
          line_id(line), latitude(lat), longitude(lon), order_in_line(order) {}

    void add_neighbor(Station* other, double dist) {
        for(const auto& n : neighbors) {
            if(n.ptr == other) return;
        }
        neighbors.push_back({other, dist});
    }

    const std::vector<Neighbor>& get_neighbors() const { return neighbors; }
    std::string get_display_name() const { return Chinese_name; }
    std::string get_unique_key() const { return std::to_string(line_id) + "_" + Chinese_name; }
    int get_line_id() const { return line_id; }
    std::string get_cn_name() const { return Chinese_name; }
};

// --- 地铁系统核心类 ---

class HangzhouMetro {
private:
    std::map<std::string, Station*> station_map;
    std::map<std::string, std::vector<Station*>> name_index;

    // 【修改】数据录入宏增加 cumulative_dist 参数
    #define ADD_S(name_cn, name_en, line, lat, lon, order, cum_dist) \
        data.push_back({name_cn, name_en, line, lat, lon, order, cum_dist})

    std::vector<RawStationData> get_real_data() {
        std::vector<RawStationData> data;
        
        // ==================== 1号线 (湘湖 - 下沙江滨 / 萧山机场) ====================
        // 主线：湘湖 → 下沙江滨；支线：火车东站 → 萧山机场
        ADD_S("湘湖", "Xianghu", 1, 30.1619, 120.2336, 1, 0);
        ADD_S("滨康路", "Binkang Rd", 1, 30.1756, 120.2147, 2, 4800);
        ADD_S("西兴", "Xixing", 1, 30.1886, 120.2069, 3, 7200);
        ADD_S("滨和路", "Binhe Rd", 1, 30.1989, 120.1986, 4, 9500);
        ADD_S("江陵路", "Jiangling Rd", 1, 30.2096, 120.1906, 5, 11800);
        ADD_S("近江", "Jinjiang", 1, 30.2386, 120.1786, 6, 15200);
        ADD_S("城站", "Chengzhan", 1, 30.2436, 120.1836, 7, 17100);
        ADD_S("定安路", "Dingan Rd", 1, 30.2486, 120.1736, 8, 18600);
        ADD_S("龙翔桥", "Longxiangqiao", 1, 30.2546, 120.1636, 9, 20100);
        ADD_S("凤起路", "Fengqi Rd", 1, 30.2626, 120.1656, 10, 21600);
        ADD_S("武林广场", "Wulin Square", 1, 30.2716, 120.1646, 11, 23100);
        ADD_S("西湖文化广场", "West Lake Cultural Square", 1, 30.2816, 120.1666, 12, 24600);
        ADD_S("打铁关", "Datieguan", 1, 30.2916, 120.1716, 13, 26800);
        ADD_S("闸弄口", "Zhalongkou", 1, 30.3016, 120.1816, 14, 28900);
        ADD_S("火车东站", "East Railway Station", 1, 30.2936, 120.2136, 15, 34200);
        ADD_S("彭埠", "Pengbu", 1, 30.2986, 120.2236, 16, 36500);
        ADD_S("七堡", "Qibao", 1, 30.3116, 120.2336, 17, 39200);
        ADD_S("九和路", "Jiuhe Rd", 1, 30.3216, 120.2436, 18, 41800);
        ADD_S("九堡", "Jiubao", 1, 30.3316, 120.2536, 19, 44200);
        ADD_S("客运中心", "Passenger Center", 1, 30.3416, 120.2636, 20, 46800);
        ADD_S("下沙西", "Xiasha West", 1, 30.3516, 120.2736, 21, 49500);
        ADD_S("金沙湖", "Jinsha Lake", 1, 30.3616, 120.2836, 22, 52000);
        ADD_S("高沙路", "Gaosha Rd", 1, 30.3716, 120.2936, 23, 54500);
        ADD_S("文泽路", "Wenze Rd", 1, 30.3816, 120.3036, 24, 57000);
        ADD_S("下沙江滨", "Xiasha Jiangbin", 1, 30.3916, 120.3136, 25, 59800);
        // 1号线机场支线（火车东站 → 萧山机场）
        ADD_S("七堡南", "Qibao South", 1, 30.2886, 120.2436, 26, 38000);
        ADD_S("九堡东", "Jiubao East", 1, 30.2786, 120.2636, 27, 41000);
        ADD_S("客运中心东", "Passenger Center East", 1, 30.2686, 120.2836, 28, 44000);
        ADD_S("下沙东", "Xiasha East", 1, 30.2586, 120.3036, 29, 47000);
        ADD_S("义蓬东", "Yipeng East", 1, 30.2486, 120.3436, 30, 52000);
        ADD_S("永盛路", "Yongsheng Rd", 1, 30.2586, 120.4136, 31, 62000);
        ADD_S("萧山国际机场", "Xiaoshan Int'l Airport", 1, 30.2386, 120.4336, 32, 66000);

        // ==================== 2号线 (朝阳 - 良渚) ====================
        ADD_S("朝阳", "Chaoyang", 2, 30.1566, 120.2786, 1, 0);
        ADD_S("曹家桥", "Caojiaqiao", 2, 30.1666, 120.2686, 2, 2800);
        ADD_S("潘水", "Panshui", 2, 30.1766, 120.2586, 3, 5200);
        ADD_S("人民路", "Renmin Rd", 2, 30.1866, 120.2486, 4, 7500);
        ADD_S("杭发厂", "Hangfachang", 2, 30.1966, 120.2386, 5, 9800);
        ADD_S("人民广场", "Renmin Square", 2, 30.2066, 120.2286, 6, 12200);
        ADD_S("建设一路", "Jianshe 1st Rd", 2, 30.2166, 120.2186, 7, 14800);
        ADD_S("建设三路", "Jianshe 3rd Rd", 2, 30.2266, 120.2086, 8, 17200);
        ADD_S("振宁路", "Zhenning Rd", 2, 30.2366, 120.1986, 9, 19800);
        ADD_S("飞虹路", "Feihong Rd", 2, 30.2466, 120.1886, 10, 22500);
        ADD_S("钱江路", "Qianjiang Rd", 2, 30.2566, 120.1786, 11, 25200);
        ADD_S("庆春广场", "Qingchun Square", 2, 30.2666, 120.1686, 12, 27800);
        ADD_S("凤起路", "Fengqi Rd", 2, 30.2626, 120.1656, 13, 30500);
        ADD_S("武林门", "Wulinmen", 2, 30.2726, 120.1556, 14, 32800);
        ADD_S("沈塘桥", "Shentangqiao", 2, 30.2826, 120.1456, 15, 35200);
        ADD_S("下宁岗", "Xianinggang", 2, 30.2926, 120.1356, 16, 37800);
        ADD_S("学院路", "Xueyuan Rd", 2, 30.3026, 120.1256, 17, 40200);
        ADD_S("文新", "Wenxin", 2, 30.3126, 120.1156, 18, 43000);
        ADD_S("三坝", "Sanba", 2, 30.3226, 120.1056, 19, 45800);
        ADD_S("虾龙圩", "Xialongwei", 2, 30.3326, 120.0956, 20, 48500);
        ADD_S("浙大紫金港", "Zhejiang Univ. Zijingang", 2, 30.3426, 120.0856, 21, 51200);
        ADD_S("金家渡", "Jinjiaodu", 2, 30.3526, 120.0756, 22, 54000);
        ADD_S("墩祥街", "Dunxiang St", 2, 30.3626, 120.0656, 23, 56800);
        ADD_S("白洋", "Baiyang", 2, 30.3726, 120.0556, 24, 59500);
        ADD_S("杜甫村", "Dufu Village", 2, 30.3826, 120.0456, 25, 62200);
        ADD_S("良渚", "Liangzhu", 2, 30.3926, 120.0356, 26, 65000);

        // ==================== 3号线 (星桥 - 吴山前村) ====================
        ADD_S("星桥", "Xingqiao", 3, 30.3886, 120.2186, 1, 0);
        ADD_S("黄鹤山", "Huangheshan", 3, 30.3786, 120.2086, 2, 3200);
        ADD_S("华鹤路", "Huahe Rd", 3, 30.3686, 120.1986, 3, 5800);
        ADD_S("同协路", "Tongxie Rd", 3, 30.3586, 120.1886, 4, 8500);
        ADD_S("丁桥", "Dingqiao", 3, 30.3486, 120.1786, 5, 11000);
        ADD_S("桃花湖公园", "Taohua Lake Park", 3, 30.3386, 120.1686, 6, 13800);
        ADD_S("竹屿", "Zhuyu", 3, 30.3286, 120.1586, 7, 16200);
        ADD_S("新天地街", "Xintiandi St", 3, 30.3186, 120.1486, 8, 18800);
        ADD_S("汽轮广场", "Qilun Square", 3, 30.3086, 120.1386, 9, 21500);
        ADD_S("善贤", "Shanxian", 3, 30.3016, 120.1316, 10, 24200);
        ADD_S("潮王路", "Chaowang Rd", 3, 30.2986, 120.1286, 11, 26800);
        ADD_S("西湖文化广场", "West Lake Cultural Square", 3, 30.2816, 120.1666, 12, 29500);
        ADD_S("武林广场", "Wulin Square", 3, 30.2716, 120.1646, 13, 31200);
        ADD_S("武林门", "Wulinmen", 3, 30.2726, 120.1556, 14, 33500);
        ADD_S("黄龙洞", "Huanglong Cave", 3, 30.2656, 120.1456, 15, 36000);
        ADD_S("黄龙体育中心", "Huanglong Sports Center", 3, 30.2686, 120.1386, 16, 38500);
        ADD_S("古荡新村", "Gudang Xincun", 3, 30.2786, 120.1286, 17, 41200);
        ADD_S("古翠路", "Gucui Rd", 3, 30.2886, 120.1186, 18, 43800);
        ADD_S("联胜路", "Liansheng Rd", 3, 30.2986, 120.1086, 19, 46500);
        ADD_S("花坞", "Huawu", 3, 30.3086, 120.0986, 20, 49200);
        ADD_S("东岳", "Dongyue", 3, 30.3186, 120.0886, 21, 52000);
        ADD_S("西溪湿地南", "Xixi Wetland South", 3, 30.3286, 120.0786, 22, 54800);
        ADD_S("洪园", "Hongyuan", 3, 30.3386, 120.0686, 23, 57500);
        ADD_S("高教路", "Gaojiao Rd", 3, 30.3486, 120.0586, 24, 60200);
        ADD_S("全丰", "Quanfeng", 3, 30.3586, 120.0486, 25, 63000);
        ADD_S("创明路", "Chuangming Rd", 3, 30.3686, 120.0386, 26, 65800);
        ADD_S("绿汀路", "Lvting Rd", 3, 30.1316, 120.0116, 27, 68500);
        ADD_S("火车西站", "West Railway Station", 3, 30.2886, 120.0086, 28, 72000);
        ADD_S("吴山前村", "Wushan Qiancun", 3, 30.2986, 120.0016, 29, 75000);

        // ==================== 4号线 (浦沿 - 池华街) ====================
        ADD_S("浦沿", "Puyan", 4, 30.1886, 120.1486, 1, 0);
        ADD_S("杨家墩", "Yangjiadun", 4, 30.1956, 120.1556, 2, 1800);
        ADD_S("中医药大学", "TCM University", 4, 30.2086, 120.1686, 3, 5500);
        ADD_S("联庄", "Lianzhuang", 4, 30.2156, 120.1756, 4, 7800);
        ADD_S("水澄桥", "Shuichengqiao", 4, 30.2226, 120.1826, 5, 9200);
        ADD_S("复兴路", "Fuxing Rd", 4, 30.2286, 120.1856, 6, 10200);
        ADD_S("南星桥", "Nanxingqiao", 4, 30.2356, 120.1886, 7, 11800);
        ADD_S("甬江路", "Yongjiang Rd", 4, 30.2426, 120.1856, 8, 13500);
        ADD_S("近江", "Jinjiang", 4, 30.2486, 120.1786, 9, 15200);
        ADD_S("城星路", "Chengxing Rd", 4, 30.2526, 120.1756, 10, 16800);
        ADD_S("市民中心", "Citizen Center", 4, 30.2566, 120.1726, 11, 18200);
        ADD_S("江锦路", "Jiangjin Rd", 4, 30.2586, 120.1756, 12, 19800);
        ADD_S("钱江路", "Qianjiang Rd", 4, 30.2626, 120.1786, 13, 21500);
        ADD_S("景芳", "Jingfang", 4, 30.2726, 120.1886, 14, 24000);
        ADD_S("新塘", "Xintang", 4, 30.2826, 120.1986, 15, 26500);
        ADD_S("新风", "Xinfeng", 4, 30.2886, 120.2056, 16, 28800);
        ADD_S("火车东站", "East Railway Station", 4, 30.2936, 120.2136, 17, 31200);
        ADD_S("彭埠", "Pengbu", 4, 30.2986, 120.2236, 18, 33800);
        ADD_S("明石路", "Mingshi Rd", 4, 30.3086, 120.2336, 19, 36200);
        ADD_S("黎明", "Liming", 4, 30.3186, 120.2436, 20, 38500);
        ADD_S("笕桥老街", "Jianqiao Old St", 4, 30.3286, 120.2536, 21, 40800);
        ADD_S("华中南路", "Huazhong South Rd", 4, 30.3386, 120.2436, 22, 43200);
        ADD_S("新天地街", "Xintiandi St", 4, 30.3486, 120.2336, 23, 45500);
        ADD_S("皋亭坝", "Gaotingba", 4, 30.3586, 120.2236, 24, 47800);
        ADD_S("桃源街", "Taoyuan St", 4, 30.3686, 120.2136, 25, 50000);
        ADD_S("吴家角港", "Wujiajiaogang", 4, 30.3786, 120.2036, 26, 52200);
        ADD_S("独城生态公园", "Ducheng Eco Park", 4, 30.3886, 120.1936, 27, 54500);
        ADD_S("平安桥", "Ping'an Bridge", 4, 30.3986, 120.1836, 28, 56800);
        ADD_S("储运路", "Chuyun Rd", 4, 30.4086, 120.1736, 29, 59000);
        ADD_S("杭行路", "Hangxing Rd", 4, 30.4186, 120.1636, 30, 61200);
        ADD_S("好运街", "Haoyun St", 4, 30.4286, 120.1536, 31, 63500);
        ADD_S("金家渡", "Jinjiaodu", 4, 30.4386, 120.1436, 32, 65800);
        ADD_S("池华街", "Chihua St", 4, 30.4486, 120.1336, 33, 68000);

        // ==================== 5号线 (南湖东 - 姑娘桥) ====================
        // 注：南湖东为5号线西端终点
        ADD_S("南湖东", "Nanhu East", 5, 30.0916, 119.9716, 1, 0);
        ADD_S("绿汀路", "Lvting Rd", 5, 30.1316, 120.0116, 2, 5000);
        ADD_S("创景路", "Chuangjing Rd", 5, 30.1416, 120.0216, 3, 8000);
        ADD_S("葛巷", "Gexiang", 5, 30.1516, 120.0316, 4, 11000);
        ADD_S("杭师大仓前", "HZNU Cangqian", 5, 30.1616, 120.0416, 5, 14000);
        ADD_S("永福", "Yongfu", 5, 30.1716, 120.0516, 6, 17000);
        ADD_S("五常", "Wuchang", 5, 30.1816, 120.0616, 7, 20000);
        ADD_S("蒋村", "Jiangcun", 5, 30.1916, 120.0716, 8, 23000);
        ADD_S("萍水街", "Pingshui St", 5, 30.2016, 120.0816, 9, 26000);
        ADD_S("香积寺路", "Xiangji Temple Rd", 5, 30.2116, 120.0916, 10, 29000);
        ADD_S("西文街", "Xiwen St", 5, 30.2216, 120.1016, 11, 32000);
        ADD_S("善贤", "Shanxian", 5, 30.2316, 120.1116, 12, 35000);
        ADD_S("拱宸桥东", "Gongchenqiao East", 5, 30.2416, 120.1216, 13, 38000);
        ADD_S("大运河", "Grand Canal", 5, 30.2516, 120.1316, 14, 41000);
        ADD_S("和睦", "Hemu", 5, 30.2616, 120.1416, 15, 44000);
        ADD_S("浙工大", "Zhejiang Univ. of Tech", 5, 30.2716, 120.1516, 16, 47000);
        ADD_S("和平广场", "Heping Square", 5, 30.2816, 120.1616, 17, 50000);
        ADD_S("打铁关", "Datieguan", 5, 30.2916, 120.1716, 18, 53000);
        ADD_S("宝善桥", "Baoshanqiao", 5, 30.2386, 120.2086, 19, 56000);
        ADD_S("建国北路", "Jianguo North Rd", 5, 30.2286, 120.2186, 20, 58500);
        ADD_S("人民广场", "Renmin Square", 5, 30.2066, 120.2286, 21, 61000);
        ADD_S("金鸡路", "Jinji Rd", 5, 30.2186, 120.2386, 22, 63500);
        ADD_S("博奥路", "Bo'ao Rd", 5, 30.2086, 120.2486, 23, 66000);
        ADD_S("通惠中路", "Tonghui Middle Rd", 5, 30.1986, 120.2586, 24, 68500);
        ADD_S("育才北路", "Yucai North Rd", 5, 30.1886, 120.2686, 25, 71000);
        ADD_S("火车南站", "South Railway Station", 5, 30.1786, 120.2786, 26, 74000);
        ADD_S("双桥", "Shuangqiao", 5, 30.1686, 120.2886, 27, 77000);
        ADD_S("姑娘桥", "Guniangqiao", 5, 30.1586, 120.2986, 28, 80000);

        // ==================== 6号线 主线 (枸桔弄 - 桂花西路) ====================
        ADD_S("枸桔弄", "Goujunong", 6, 30.3086, 120.2286, 1, 0);
        ADD_S("火车东站(东广场)", "East Railway Station (East Sq)", 6, 30.2986, 120.2186, 2, 2500);
        ADD_S("元宝塘", "Yuanbaotang", 6, 30.2886, 120.2086, 3, 5000);
        ADD_S("昙花庵路", "Tanhuatan Rd", 6, 30.2786, 120.1986, 4, 7500);
        ADD_S("三堡", "Sanbao", 6, 30.2686, 120.1886, 5, 10000);
        ADD_S("亚运村", "Asian Games Village", 6, 30.2586, 120.1786, 6, 12500);
        ADD_S("丰北", "Fengbei", 6, 30.2486, 120.1686, 7, 15000);
        ADD_S("钱江世纪城", "Qianjiang Century City", 6, 30.2386, 120.1586, 8, 17500);
        ADD_S("博览中心", "Expo Center", 6, 30.2286, 120.1486, 9, 20000);
        ADD_S("奥体中心", "Olympic Sports Center", 6, 30.2186, 120.1386, 10, 22500);
        ADD_S("星民", "Xingmin", 6, 30.2086, 120.1286, 11, 25000);
        ADD_S("江陵路", "Jiangling Rd", 6, 30.1986, 120.1186, 12, 27500);
        ADD_S("江汉路", "Jianghan Rd", 6, 30.1886, 120.1086, 13, 30000);
        ADD_S("长河", "Changhe", 6, 30.1786, 120.0986, 14, 32500);
        ADD_S("建业路", "Jianye Rd", 6, 30.1686, 120.0886, 15, 35000);
        ADD_S("诚业路", "Chengye Rd", 6, 30.1586, 120.0786, 16, 37500);
        ADD_S("伟业路", "Weiye Rd", 6, 30.1486, 120.0686, 17, 40000);
        ADD_S("中医药大学", "TCM University", 6, 30.1386, 120.0586, 18, 42500);
        ADD_S("西浦路", "Xipu Rd", 6, 30.1286, 120.0486, 19, 45000);
        ADD_S("之江文化中心", "Zhijiang Cultural Center", 6, 30.1186, 120.0386, 20, 47500);
        ADD_S("枫桦西路", "Fenghua West Rd", 6, 30.1086, 120.0286, 21, 50000);
        ADD_S("美院象山", "CAA Xiangshan", 6, 30.0986, 120.0186, 22, 52500);
        ADD_S("音乐学院", "Conservatory of Music", 6, 30.0886, 120.0086, 23, 55000);
        ADD_S("中村", "Zhongcun", 6, 30.0786, 119.9986, 24, 57500);
        ADD_S("野生动物园东", "Safari Park East", 6, 30.0686, 119.9886, 25, 60000);
        ADD_S("银湖", "Yinhu", 6, 30.0586, 119.9786, 26, 62500);
        ADD_S("虎啸杏", "Huxiaoxing", 6, 30.0486, 119.9686, 27, 65000);
        ADD_S("受降", "Shouxiang", 6, 30.0386, 119.9586, 28, 67500);
        ADD_S("富阳客运中心", "Fuyang Passenger Center", 6, 30.0286, 119.9486, 29, 70000);
        ADD_S("高桥", "Gaoqiao", 6, 30.0186, 119.9386, 30, 72500);
        ADD_S("阳陂湖", "Yangpi Lake", 6, 30.0086, 119.9286, 31, 75000);
        ADD_S("公望街", "Gongwang St", 6, 29.9986, 119.9186, 32, 77500);
        ADD_S("桂花西路", "Guihua West Rd", 6, 29.9886, 119.9086, 33, 80000);

        // ==================== 6号线 双浦支线 (美院象山 - 双浦) ====================
        ADD_S("霞鸣街", "Xiaming St", 6, 30.0886, 120.0086, 101, 55000);
        ADD_S("科海路", "Kehai Rd", 6, 30.0786, 119.9986, 102, 57500);
        ADD_S("双浦", "Shuangpu", 6, 30.0686, 119.9886, 103, 60000);

        // ==================== 7号线 (吴山广场 - 江东二路) ====================
        ADD_S("吴山广场", "Wushan Square", 7, 30.2486, 120.1686, 1, 0);
        ADD_S("江城路", "Jiangcheng Rd", 7, 30.2386, 120.1786, 2, 2200);
        ADD_S("莫邪塘", "Moxietang", 7, 30.2286, 120.1886, 3, 4400);
        ADD_S("观音塘", "Guanyintang", 7, 30.2186, 120.1986, 4, 6600);
        ADD_S("市民中心", "Citizen Center", 7, 30.2086, 120.2086, 5, 8800);
        ADD_S("奥体中心", "Olympic Sports Center", 7, 30.1986, 120.2186, 6, 11000);
        ADD_S("兴议", "Xingyi", 7, 30.1886, 120.2286, 7, 13200);
        ADD_S("明星路", "Mingxing Rd", 7, 30.1786, 120.2386, 8, 15400);
        ADD_S("建设三路", "Jianshe 3rd Rd", 7, 30.1686, 120.2486, 9, 17600);
        ADD_S("新兴路", "Xinxing Rd", 7, 30.1586, 120.2586, 10, 19800);
        ADD_S("新汉路", "Xinhan Rd", 7, 30.1486, 120.2686, 11, 22000);
        ADD_S("新街", "Xinjie", 7, 30.1386, 120.2786, 12, 24200);
        ADD_S("合欢路", "Hehuan Rd", 7, 30.1286, 120.2886, 13, 26400);
        ADD_S("盈中", "Yingzhong", 7, 30.1186, 120.2986, 14, 28600);
        ADD_S("坎山", "Kanshan", 7, 30.1086, 120.3086, 15, 30800);
        ADD_S("新港", "Xingang", 7, 30.0986, 120.3186, 16, 33000);
        ADD_S("萧山国际机场", "Xiaoshan Int'l Airport", 7, 30.0886, 120.3286, 17, 35200);
        ADD_S("永盛路", "Yongsheng Rd", 7, 30.0786, 120.3386, 18, 37400);
        ADD_S("新镇路", "Xinzhen Rd", 7, 30.0686, 120.3486, 19, 39600);
        ADD_S("义蓬", "Yipeng", 7, 30.0586, 120.3586, 20, 41800);
        ADD_S("塘新线", "Tangxin Line", 7, 30.0486, 120.3686, 21, 44000);
        ADD_S("青六中路", "Qingliu Middle Rd", 7, 30.0386, 120.3786, 22, 46200);
        ADD_S("启成路", "Qicheng Rd", 7, 30.0286, 120.3886, 23, 48400);
        ADD_S("江东二路", "Jiangdong 2nd Rd", 7, 30.0186, 120.3986, 24, 50600);

        // ==================== 8号线 (文海南路 - 新湾路) ====================
        ADD_S("文海南路", "Wenhai South Rd", 8, 30.3186, 120.3486, 1, 0);
        ADD_S("工商大学云滨", "GSU Yunbin", 8, 30.3086, 120.3586, 2, 2800);
        ADD_S("桥头堡", "Qiaotoubao", 8, 30.2986, 120.3686, 3, 5600);
        ADD_S("河庄路", "Hezhuang Rd", 8, 30.2886, 120.3786, 4, 8400);
        ADD_S("青西三路", "Qingxi 3rd Rd", 8, 30.2786, 120.3886, 5, 11200);
        ADD_S("青六中路", "Qingliu Middle Rd", 8, 30.2686, 120.3986, 6, 14000);
        ADD_S("仓北村", "Cangbei Village", 8, 30.2586, 120.4086, 7, 16800);
        ADD_S("冯娄村", "Fenglou Village", 8, 30.2486, 120.4186, 8, 19600);
        ADD_S("新湾路", "Xinwan Rd", 8, 30.2386, 120.4286, 9, 22400);

        // ==================== 9号线 (观音塘 - 龙安) ====================
        ADD_S("观音塘", "Guanyintang", 9, 30.2186, 120.1986, 1, 0);
        ADD_S("新业路", "Xinye Rd", 9, 30.2286, 120.2086, 2, 2200);
        ADD_S("钱江路", "Qianjiang Rd", 9, 30.2386, 120.2186, 3, 4400);
        ADD_S("江河汇", "Jianghehui", 9, 30.2486, 120.2286, 4, 6600);
        ADD_S("三堡", "Sanbao", 9, 30.2586, 120.2386, 5, 8800);
        ADD_S("御道", "Yudao", 9, 30.2686, 120.2486, 6, 11000);
        ADD_S("五堡", "Wubao", 9, 30.2786, 120.2586, 7, 13200);
        ADD_S("六堡", "Liubao", 9, 30.2886, 120.2686, 8, 15400);
        ADD_S("红普南路", "Hongpu South Rd", 9, 30.2986, 120.2786, 9, 17600);
        ADD_S("九睦路", "Jiumu Rd", 9, 30.3086, 120.2886, 10, 19800);
        ADD_S("客运中心", "Passenger Center", 9, 30.3186, 120.2986, 11, 22000);
        ADD_S("乔司南", "Qiaosi South", 9, 30.3286, 120.3086, 12, 24200);
        ADD_S("乔司", "Qiaosi", 9, 30.3386, 120.3186, 13, 26400);
        ADD_S("翁梅", "Wengmei", 9, 30.3486, 120.3286, 14, 28600);
        ADD_S("临平南高铁站", "Linping South HSR Stn", 9, 30.3586, 120.3386, 15, 30800);
        ADD_S("南苑", "Nanyuan", 9, 30.3686, 120.3486, 16, 33000);
        ADD_S("临平", "Linping", 9, 30.3786, 120.3586, 17, 35200);
        ADD_S("邱山大街", "Qiushan St", 9, 30.3886, 120.3686, 18, 37400);
        ADD_S("荷禹路", "Heyu Rd", 9, 30.3986, 120.3786, 19, 39600);
        ADD_S("五洲路", "Wuzhou Rd", 9, 30.4086, 120.3886, 20, 41800);
        ADD_S("龙安", "Long'an", 9, 30.4186, 120.3986, 21, 44000);

        // ==================== 10号线 (逸盛路 - 黄龙体育中心) ====================
        ADD_S("逸盛路", "Yisheng Rd", 10, 30.4586, 120.1586, 1, 0);
        ADD_S("金德路", "Jinde Rd", 10, 30.4486, 120.1486, 2, 2500);
        ADD_S("杭行路", "Hangxing Rd", 10, 30.4386, 120.1386, 3, 5000);
        ADD_S("祥园路", "Xiangyuan Rd", 10, 30.4286, 120.1286, 4, 7500);
        ADD_S("渡驾桥", "Dujia Bridge", 10, 30.4186, 120.1186, 5, 10000);
        ADD_S("花园岗", "Huayuandang", 10, 30.4086, 120.1086, 6, 12500);
        ADD_S("和睦", "Hemu", 10, 30.3986, 120.0986, 7, 15000);
        ADD_S("北大桥", "Beida Bridge", 10, 30.3886, 120.0886, 8, 17500);
        ADD_S("翠柏路", "Cuibai Rd", 10, 30.3786, 120.0786, 9, 20000);
        ADD_S("学院路", "Xueyuan Rd", 10, 30.3686, 120.0686, 10, 22500);
        ADD_S("文三路", "Wensan Rd", 10, 30.3586, 120.0586, 11, 25000);
        ADD_S("黄龙体育中心", "Huanglong Sports Center", 10, 30.3486, 120.0486, 12, 27500);

        // ==================== 16号线 (九州街 - 绿汀路) ====================
        ADD_S("九州街", "Jiuzhou St", 16, 30.0216, 119.9016, 1, 0);
        ADD_S("临安广场", "Lin'an Square", 16, 30.0286, 119.9086, 2, 4200);
        ADD_S("农林大学", "A&F University", 16, 30.0316, 119.9116, 3, 8800);
        ADD_S("青山湖", "Qingshan Lake", 16, 30.0416, 119.9216, 4, 11500);
        ADD_S("八百里", "Balibai", 16, 30.0516, 119.9316, 5, 14200);
        ADD_S("青山湖科技城", "Qingshanhu Tech City", 16, 30.0616, 119.9416, 6, 17000);
        ADD_S("南峰", "Nanfeng", 16, 30.0816, 119.9616, 7, 21800);
        ADD_S("中泰", "Zhongtai", 16, 30.1016, 119.9816, 8, 27500);
        ADD_S("凤新路", "Fengxin Rd", 16, 30.1216, 120.0016, 9, 32800);
        ADD_S("禹航路", "Yuhang Rd", 16, 30.1116, 119.9916, 10, 30200);
        ADD_S("绿汀路", "Lvting Rd", 16, 30.1316, 120.0116, 11, 35100);

        // ==================== 19号线/机场快线 (火车西站 - 永盛路) ====================
        ADD_S("火车西站", "West Railway Station", 19, 30.2886, 120.0086, 1, 0);
        ADD_S("创景路", "Chuangjing Rd", 19, 30.2786, 120.0186, 2, 3500);
        ADD_S("海创园", "Haichuang Park", 19, 30.2686, 120.0286, 3, 7000);
        ADD_S("荆长路", "Jingchang Rd", 19, 30.2586, 120.0386, 4, 10500);
        ADD_S("西溪湿地北", "Xixi Wetland North", 19, 30.2486, 120.0486, 5, 14000);
        ADD_S("五联", "Wulian", 19, 30.2386, 120.0586, 6, 17500);
        ADD_S("文三路", "Wensan Rd", 19, 30.2286, 120.0686, 7, 21000);
        ADD_S("沈塘桥", "Shentangqiao", 19, 30.2186, 120.0786, 8, 24500);
        ADD_S("西湖文化广场", "West Lake Cultural Square", 19, 30.2086, 120.0886, 9, 28000);
        ADD_S("驿城路", "Yicheng Rd", 19, 30.1986, 120.0986, 10, 31500);
        ADD_S("火车东站(东广场)", "East Railway Station (East Sq)", 19, 30.1886, 120.1086, 11, 35000);
        ADD_S("御道", "Yudao", 19, 30.1786, 120.1186, 12, 38500);
        ADD_S("平澜路", "Pinglan Rd", 19, 30.1686, 120.1286, 13, 42000);
        ADD_S("耕文路", "Gengwen Rd", 19, 30.1586, 120.1386, 14, 45500);
        ADD_S("知行路", "Zhixing Rd", 19, 30.1486, 120.1486, 15, 49000);
        ADD_S("萧山国际机场", "Xiaoshan Int'l Airport", 19, 30.1386, 120.1586, 16, 52500);
        ADD_S("永盛路", "Yongsheng Rd", 19, 30.1286, 120.1686, 17, 56000);

        #undef ADD_S
        return data;
    }

    void build_graph() {
        // 获取原始数据，确保 raw_data 的生命周期覆盖整个函数
        auto raw_data = get_real_data();
        
        // 提取常量，明确单位，避免魔法数
        constexpr double TRANSFER_PENALTY_METERS = 50.0; // 换乘步行等效代价 (米)
        constexpr double BRANCH_6_MEIYUAN_DIST   = 52500.0;
        constexpr double BRANCH_6_XIAMING_DIST   = 55000.0;

        // 1. 创建所有站点对象
        for (size_t i = 0; i < raw_data.size(); ++i) {
            const auto& rd = raw_data[i];
            std::string key = std::to_string(rd.line_id) + "_" + rd.name_cn;
            
            // 使用 find 避免 operator[] 的隐式插入
            if (station_map.find(key) == station_map.end()) {
                Station* s = new Station(rd.name_cn, rd.name_en, rd.line_id, rd.lat, rd.lon, rd.order);
                station_map[key] = s;
                name_index[rd.name_cn].push_back(s);
            }
        }

        // 2. 【核心修改】连接同一线路相邻站点 —— 使用前缀和计算距离
        // ✅ 安全修复：存储 size_t 索引，彻底杜绝悬垂指针风险
        std::map<int, std::vector<size_t>> line_indices_map;
        for (size_t i = 0; i < raw_data.size(); ++i) {
            line_indices_map[raw_data[i].line_id].push_back(i);
        }

        for (auto& [line_id, indices] : line_indices_map) {
            // 按 order 排序确保顺序正确 (通过索引访问原数组)
            std::sort(indices.begin(), indices.end(), [&raw_data](size_t a, size_t b) {
                return raw_data[a].order < raw_data[b].order;
            });

            for (size_t i = 0; i + 1 < indices.size(); ++i) {
                const auto& d1 = raw_data[indices[i]];
                const auto& d2 = raw_data[indices[i + 1]];

                std::string key1 = std::to_string(d1.line_id) + "_" + d1.name_cn;
                std::string key2 = std::to_string(d2.line_id) + "_" + d2.name_cn;

                Station* s1 = station_map[key1];
                Station* s2 = station_map[key2];

                // 【关键】直接用前缀和相减，得到精确运营里程 (米)
                double dist = std::abs(d2.cumulative_dist - d1.cumulative_dist);

                s1->add_neighbor(s2, dist);
                s2->add_neighbor(s1, dist);
            }
            
            // 处理 6 号线支线特殊连接
            if (line_id == 6) {
                // ✅ 安全修复：使用 find() 代替 []，防止找不到站名时向 map 中插入 nullptr 脏数据
                auto it_meiyuan = station_map.find("6_美院象山");
                auto it_xiaming = station_map.find("6_霞鸣街");
                
                if (it_meiyuan != station_map.end() && it_xiaming != station_map.end()) {
                    auto* meiyuan = it_meiyuan->second;
                    auto* xiaming = it_xiaming->second;
                    
                    double branch_dist = std::abs(BRANCH_6_XIAMING_DIST - BRANCH_6_MEIYUAN_DIST); // 2500m
                    meiyuan->add_neighbor(xiaming, branch_dist);
                    xiaming->add_neighbor(meiyuan, branch_dist);
                } else {
                    // 增加容错日志，方便排查数据源问题
                    std::cerr << "[警告] 6号线支线连接失败: 美院象山=" 
                            << (it_meiyuan != station_map.end() ? "✓" : "✗") 
                            << ", 霞鸣街=" << (it_xiaming != station_map.end() ? "✓" : "✗") << std::endl;
                }
            }
        }
        
        // 3. 连接换乘站 (同名站点之间建立虚拟边)
        for (const auto& pair : name_index) {
            const std::vector<Station*>& sts = pair.second;
            if (sts.size() > 1) {
                for (size_t i = 0; i < sts.size(); ++i) {
                    for (size_t j = i + 1; j < sts.size(); ++j) {
                        sts[i]->add_neighbor(sts[j], TRANSFER_PENALTY_METERS);
                        sts[j]->add_neighbor(sts[i], TRANSFER_PENALTY_METERS);
                    }
                }
            }
        }
        
        std::cout << "[系统] 数据加载完成。共加载站点实例: " << station_map.size() << std::endl;
    }
        

public:
    HangzhouMetro() { build_graph(); }
    ~HangzhouMetro() { for (auto& p : station_map) delete p.second; }

    struct PathResult {
        double total_distance;
        std::vector<Station*> path;
        bool found;
    };

    PathResult find_shortest_path(const std::string& start_name, const std::string& end_name) {
        if (name_index.find(start_name) == name_index.end() || name_index.find(end_name) == name_index.end()) {
            return {0, {}, false};
        }

        const auto& starts = name_index[start_name];
        const auto& ends = name_index[end_name];

        std::map<Station*, double> dist;
        std::map<Station*, Station*> prev;
        
        auto cmp = [](const std::pair<double, Station*>& a, const std::pair<double, Station*>& b) {
            return a.first > b.first;
        };
        std::priority_queue<std::pair<double, Station*>, std::vector<std::pair<double, Station*>>, decltype(cmp)> pq(cmp);

        for (const auto& pair : station_map) {
            dist[pair.second] = std::numeric_limits<double>::max();
        }
        for (auto* s : starts) {
            dist[s] = 0;
            pq.push({0, s});
            prev[s] = nullptr;
        }

        while (!pq.empty()) {
            auto [d, u] = pq.top(); pq.pop();
            if (d > dist[u]) continue;

            // 检查是否到达终点
            for (auto* e : ends) {
                if (u == e) {
                    std::vector<Station*> path;
                    Station* curr = u;
                    while (curr) { path.push_back(curr); curr = prev[curr]; }
                    std::reverse(path.begin(), path.end());
                    return {d, path, true};
                }
            }

            for (const auto& nb : u->get_neighbors()) {
                double new_dist = d + nb.dist;
                if (new_dist < dist[nb.ptr]) {
                    dist[nb.ptr] = new_dist;
                    prev[nb.ptr] = u;
                    pq.push({new_dist, nb.ptr});
                }
            }
        }
        return {0, {}, false};
    }
};

std::string to_lower_trim(const std::string& s) {
    std::string res = s;
    std::transform(res.begin(), res.end(), res.begin(), ::tolower);
    res.erase(std::remove_if(res.begin(), res.end(), ::isspace), res.end());
    return res;
}

int main() {
#ifdef _WIN32
    system("chcp 65001");
#endif
    HangzhouMetro metro;
    std::cout << "========================================" << std::endl;
    std::cout << "   杭州地铁最短路径查询系统 (前缀和版)" << std::endl;
    std::cout << "========================================" << std::endl;
    std::cout << "提示: 输入 'q' 或 'quit' 退出" << std::endl;

    while (true) {
        std::string start, end;
        std::cout << "\n[起点] >> ";
        if (!std::getline(std::cin, start)) break;
        if (to_lower_trim(start) == "q" || to_lower_trim(start) == "quit") break;
        if (start.empty()) continue;

        std::cout << "[终点] >> ";
        if (!std::getline(std::cin, end)) break;
        if (to_lower_trim(end) == "q" || to_lower_trim(end) == "quit") break;
        if (end.empty()) continue;

        auto result = metro.find_shortest_path(start, end);
        if (result.found) {
            // ===== Bug 修复：换乘站被算两次 =====
            // path 中同一物理换乘站会是两条线路的相邻实例(中文名相同)，
            // 这里把"同名连续节点"折叠成一个物理站，避免重复计数与重复打印。
            std::vector<Station*> uniq;        // 折叠后的物理站序列
            std::vector<bool> transfer_at;     // 该物理站是否为换乘站
            for (size_t i = 0; i < result.path.size(); ++i) {
                Station* s = result.path[i];
                if (!uniq.empty() && uniq.back()->get_cn_name() == s->get_cn_name()) {
                    // 与上一节点同名 => 同一物理换乘站，合并，仅标记换乘，不计新站
                    transfer_at.back() = true;
                    continue;
                }
                uniq.push_back(s);
                transfer_at.push_back(false);
            }

            std::cout << "\n--- 路线规划结果 ---" << std::endl;
            std::cout << "总距离: " << std::fixed << std::setprecision(2) << (result.total_distance / 1000.0) << " km" << std::endl;
            std::cout << "途经站点 (" << uniq.size() << "站):" << std::endl;

            int current_line = -1;
            for (size_t i = 0; i < uniq.size(); ++i) {
                Station* s = uniq[i];
                int line = s->get_line_id();

                // 线路切换提示（首站或进入新线路时）
                if (i == 0 || line != current_line) {
                    std::cout << "  (乘坐 " << line << "号线)" << std::endl;
                    current_line = line;
                }

                std::cout << "    -> " << s->get_display_name();
                if (transfer_at[i]) std::cout << " [换乘]";
                std::cout << std::endl;
            }
        } else {
            std::cout << "\n[错误] 未找到路径，请检查站名是否正确。" << std::endl;
        }
    }
    std::cout << "感谢使用，再见！" << std::endl;
    return 0;
}