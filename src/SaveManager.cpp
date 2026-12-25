#include "SaveManager.hpp"
#include <fstream>
#include <filesystem>


namespace SaveManager {
        bool save(const SaveData& data, const std::string& filepath){
            std::string tempPath = filepath + ".tmp";
            std::ofstream file(tempPath);
            if(!file.is_open()) return false;

            file << "VERSION 1" << "\n";
            file << "COINS " << data.coins << "\n";
            file << "INVENTORY_SIZE " << data.inventorySize << "\n";

            for(const auto& slot : data.slots){
                file << "SLOT " << slot.idx << " "
                     << static_cast<int>(slot.type) << " "
                     << slot.quantity << "\n";
            }

            file << "FARM " << data.rows << " " << data.cols << "\n";
            for(const auto& plot : data.plots){
                file << "PLOT " << plot.idx << " "
                     << static_cast<int>(plot.type) << " "
                     << static_cast<int>(plot.stage) << " "
                     << plot.elapsedTime << "\n";
            }

            for(const auto& idx : data.unlockedPlots){
                file << "UNLOCKED_PLOT " << idx << "\n";
            }

            file << "SAVE_TIMESTAMP " << getCurrentUnixTimestamp() << "\n";

            file.close();
            if(!file) return false;

            std::error_code ec;
            std::filesystem::rename(tempPath, filepath, ec);
            return !ec;
        }


        std::optional<SaveData> load(const std::string& filepath){
            std::ifstream file(filepath);
            if(!file.is_open()) return std::nullopt;

            SaveData data;
            std::string tag;

            while(file >> tag){
                if(tag == "VERSION"){
                    int version = 0;
                    file >> version;
                    if(version != 1) return std::nullopt;
                }
                else if(tag == "COINS"){
                    file >> data.coins;
                }
                else if (tag == "INVENTORY_SIZE") {
                    file >> data.inventorySize;
                } else if(tag == "SLOT"){
                    int idx, typeInt, qty;
                    if(file >> idx >> typeInt >> qty){
                        data.slots.push_back({idx, static_cast<ItemType>(typeInt), qty});
                    }
                }
                else if(tag == "FARM"){
                    file >> data.rows >> data.cols;
                }
                else if(tag == "PLOT"){
                    int idx, typeInt, stageInt;
                    float elapsed;

                    if(file >> idx >> typeInt >> stageInt >> elapsed){
                        data.plots.push_back({
                            idx,
                            static_cast<PlantType>(typeInt),
                            static_cast<GrowthStage>(stageInt),
                            elapsed
                        });
                    }
                }
                else if(tag == "UNLOCKED_PLOT"){
                    int idx;
                    if(file >> idx){
                        data.unlockedPlots.push_back(idx);
                    }
                }
                else if(tag == "SAVE_TIMESTAMP"){
                    std::int64_t savedAt;
                    if(file >> savedAt){
                        data.savedAt = savedAt;
                    }
                }
            }

            return data;
        }

}

