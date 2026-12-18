#include <Geode/Geode.hpp>
#include <Geode/modify/MenuLayer.hpp>
#include <Geode/modify/GameLevelManager.hpp>
#include <Geode/modify/PlayerObject.hpp>
#include <Geode/modify/PlayLayer.hpp>
#include <Geode/modify/GameManager.hpp>
#include <vector>

using namespace geode::prelude;

struct ModLevel {
    const char* nameEs;
    const char* nameEn;
    int stars;
    int diff; // 1=Easy, 2=Normal, 3=Hard, 4=Harder, 5=Insane, 6=Demon
    int demonDiff; // 3=Easy, 4=Medium, 0=Hard, 5=Insane, 6=Extreme
    int songID;
    int customGamemode; // 1..9=New Gamemodes
};

static int g_activeCustomMode = 0;

static const std::vector<ModLevel> CLASSIC_LEVELS = {
    {"Cacao Cero", "Zero Cacao", 2, 1, 0, 0, 1},
    {"Alergia Dulce", "Sweet Allergy", 2, 1, 0, 1, 2},
    {"Fresa Suprema", "Supreme Strawberry", 3, 2, 0, 2, 3},
    {"Cero Azucar", "Zero Sugar", 3, 2, 0, 3, 4},
    {"Rechazo Total", "Total Rejection", 4, 3, 0, 4, 5},
    {"Vainilla Pura", "Pure Vanilla", 4, 3, 0, 5, 6},
    {"Sabor Prohibido", "Forbidden Flavor", 5, 3, 0, 6, 7},
    {"Rant Inicial", "Initial Rant", 6, 4, 0, 7, 8},
    {"Sin Calorias", "No Calories", 6, 4, 0, 8, 9},
    {"Menta Acida", "Sour Mint", 7, 4, 0, 9, 1},
    {"El Gato de Fresa", "The Strawberry Cat", 8, 5, 0, 10, 4},
    {"Ridiculos Infantiles", "Childish Ridiculous", 10, 6, 3, 11, 8},
    {"Ya Soy Grande", "I'm Grown Up Now", 5, 3, 0, 12, 2},
    {"Basta de Dulces", "Enough Sweets", 6, 4, 0, 13, 6},
    {"Limon Explosivo", "Explosive Lemon", 7, 4, 0, 14, 7},
    {"Fabrica Destruida", "Destroyed Factory", 8, 5, 0, 15, 9},
    {"Cosas de Chicas Grandes", "Grown Girl Stuff", 8, 5, 0, 16, 3},
    {"Tornado de Frutas", "Fruit Tornado", 9, 5, 0, 17, 5},
    {"Amargura Pura", "Pure Bitterness", 10, 6, 4, 18, 4},
    {"Caramelo Quemado", "Burnt Caramel", 7, 4, 0, 19, 1},
    {"Alerta de Cacao", "Cacao Alert", 8, 5, 0, 20, 9},
    {"Escudo Anti-Dulce", "Anti-Sweet Shield", 8, 5, 0, 21, 7},
    {"Me Tienen Cansada", "I'm Tired of You All", 9, 5, 0, 22, 8},
    {"Parecen Bebes", "You Act Like Babies", 10, 6, 4, 23, 2},
    {"Turbo Fresa", "Turbo Strawberry", 8, 5, 0, 0, 1},
    {"Galleta Rota", "Broken Cookie", 9, 5, 0, 1, 5},
    {"Nube Acida", "Sour Cloud", 9, 5, 0, 2, 7},
    {"Furia Rosada", "Pink Fury", 9, 5, 0, 3, 4},
    {"Colapso de Azucar", "Sugar Collapse", 10, 6, 0, 4, 9},
    {"Invasion Frutal", "Fruit Invasion", 9, 5, 0, 5, 6},
    {"Zona Libre de Cacao", "Cacao-Free Zone", 9, 5, 0, 6, 3},
    {"El Juicio de Mely", "Mely's Judgment", 10, 6, 5, 7, 8},
    {"Sinfonia Amarga", "Bitter Symphony", 9, 5, 0, 8, 5},
    {"Odio el Chocolate", "I Hate Chocolate", 10, 6, 6, 9, 4}
};

std::string getGalaxyName(int idx, bool isEn) {
    static const char* es[] = {
        "Orbita de Fresa", "Asteroide Acido", "Luna de Vainilla", "Crater Sin Azucar", "Cometa Rosado",
        "Nebulosa Frutal", "Gravedad Cero Cacao", "Satelite Menta", "Anillos de Limon", "Eclipse Amargo",
        "Planeta Polvo Estelar", "Estacion Anti-Dulce", "Meteoro Crujiente", "Via Lactea Sin Leche", "Supernova de Fresa",
        "Constelacion Gato", "Agujero Blanco", "Planeta Hielo Acido", "Tormenta Solar", "Abismo de Cacao",
        "Propulsor Galactico", "Lluvia de Estrellas", "Planeta Cristal", "Orbita Inversa", "Horizonte de Eventos",
        "Nucleo de Menta", "Cosmos Indignado", "Planeta Fantasma", "Pulsar Electrico", "Galaxia Espiral",
        "Planeta Volcan", "Rayo Cosmico", "Dimensiones Ocultas", "Planeta Espejo", "Sonda Espacial",
        "Cinturon de Asteroides", "Planeta Sombra", "Aurora Boreal", "Singularidad", "Planeta Mecanico",
        "Estrella Fugaz", "Vortice Estelar", "Planeta Oceanico", "Quasar Furioso", "Nebulosa Oscura",
        "Planeta Toxico", "Luz Infinita", "Crucero Intergalactico", "Colision Planetaria", "Planeta Perdido",
        "Paradoja Temporal", "Estrella Enana", "Frontera Final", "Infierno Galactico", "Trono Estelar",
        "Juicio Cosmico", "Ascension Rosada", "El Fin del Cacao", "Despertar Supremo", "La Emperatriz de Fresa"
    };
    static const char* en[] = {
        "Strawberry Orbit", "Sour Asteroid", "Vanilla Moon", "Sugarless Crater", "Pink Comet",
        "Fruit Nebula", "Zero Cacao Gravity", "Mint Satellite", "Lemon Rings", "Bitter Eclipse",
        "Stardust Planet", "Anti-Sweet Station", "Crunchy Meteor", "Dairy-Free Milky Way", "Strawberry Supernova",
        "Cat Constellation", "White Hole", "Sour Ice Planet", "Solar Storm", "Cacao Abyss",
        "Galactic Thruster", "Star Shower", "Crystal Planet", "Reverse Orbit", "Event Horizon",
        "Mint Core", "Indignant Cosmos", "Ghost Planet", "Electric Pulsar", "Spiral Galaxy",
        "Volcano Planet", "Cosmic Ray", "Hidden Dimensions", "Mirror Planet", "Space Probe",
        "Asteroid Belt", "Shadow Planet", "Aurora Borealis", "Singularity", "Mechanical Planet",
        "Shooting Star", "Stellar Vortex", "Oceanic Planet", "Furious Quasar", "Dark Nebula",
        "Toxic Planet", "Infinite Light", "Intergalactic Cruiser", "Planetary Collision", "Lost Planet",
        "Time Paradox", "Dwarf Star", "Final Frontier", "Galactic Inferno", "Stellar Throne",
        "Cosmic Judgment", "Pink Ascension", "The End of Cacao", "Supreme Awakening", "The Strawberry Empress"
    };
    return isEn ? en[idx] : es[idx];
}

std::string getFortressName(int idx, bool isEn) {
    static const char* es[] = {
        "La Puerta Principal", "Patio de Entrada", "Pasillo Sospechoso", "Escaleras de Piedra", "Cocina Abandonada",
        "Sotano Frio", "Calabozo Dulce", "Puente Colgante", "Torre del Reloj", "Guardian de la Puerta",
        "Biblioteca Polvorienta", "Sala de Trofeos", "Balcon Ventoso", "Almacen de Fresas", "Tunel Secreto",
        "Foso de Lava", "Muro Escalable", "Jardin Marchito", "Sala de Espejos", "El Primer Obstaculo",
        "Engranajes Gigantes", "Pasadizo Oscuro", "Camara de Eco", "Piso Resbaladizo", "Ascensor Roto",
        "Galeria de Retratos", "Trampas de Pinchos", "Observatorio Alto", "Corredor de Fuego", "El Laberinto Amargo",
        "Tejado Peligroso", "Campanario", "Santuario Oculto", "Puente de Cristal", "Sala del Trono Falso",
        "Cripta Antigua", "Torre de Vigilancia", "Abismo Interior", "Muralla Exterior", "Pesadilla en la Torre",
        "Camara Real", "Escaleras Infinitas", "Salon de Banquetes", "Pasillo de las Sombras", "Fabrica Subterranea",
        "Boveda Blindada", "Nucleo de la Fortaleza", "Cima Ventosa", "El Ultimo Ascenso", "Furia en las Alturas",
        "Antesala del Trono", "Corredor Final", "Las Puertas del Rant", "Piso de Cristal", "El Desafio Supremo",
        "Sin Vuelta Atras", "El Aliento del Gato", "La Gran Verdad", "Confrontacion Directa", "La Reina Odia el Chocolate"
    };
    static const char* en[] = {
        "The Main Gate", "Entrance Courtyard", "Suspicious Hallway", "Stone Stairs", "Abandoned Kitchen",
        "Cold Basement", "Sweet Dungeon", "Suspension Bridge", "Clock Tower", "Gate Guardian",
        "Dusty Library", "Trophy Room", "Windy Balcony", "Strawberry Storage", "Secret Tunnel",
        "Lava Pit", "Climbable Wall", "Withered Garden", "Hall of Mirrors", "The First Obstacle",
        "Giant Gears", "Dark Passage", "Echo Chamber", "Slippery Floor", "Broken Elevator",
        "Portrait Gallery", "Spike Traps", "High Observatory", "Fire Corridor", "The Bitter Maze",
        "Dangerous Roof", "Bell Tower", "Hidden Sanctuary", "Crystal Bridge", "False Throne Room",
        "Ancient Crypt", "Watchtower", "Inner Abyss", "Outer Wall", "Nightmare in the Tower",
        "Royal Chamber", "Infinite Stairs", "Banquet Hall", "Hall of Shadows", "Underground Factory",
        "Armored Vault", "Fortress Core", "Windy Peak", "The Last Ascent", "Fury in the Heights",
        "Throne Anteroom", "Final Corridor", "The Gates of Rant", "Glass Floor", "The Supreme Challenge",
        "No Turning Back", "The Cat's Breath", "The Great Truth", "Direct Confrontation", "The Queen Hates Chocolate"
    };
    return isEn ? en[idx] : es[idx];
}

std::string generateCourse(int seed, int diff, bool platformer) {
    int r = platformer ? 90 : (seed * 41) % 255;
    int g = platformer ? 40 : (seed * 83) % 160;
    int b = platformer ? 130 : 180 + (seed * 29) % 75;
    int platFlag = platformer ? 1 : 0;

    std::string data = fmt::format(
        "kS38,1_{}_2_{}_3_{}_11_255_12_255_13_255_4_-1_6_1000_7_1_15_1_18_0_8_1|"
        "1_0_2_102_3_255_11_255_12_255_13_255_4_-1_6_1001_7_1_15_1_18_0_8_1|,"
        "kA13,0,kA15,0,kA16,0,kA14,,kA6,{},kA7,{},kA17,1,kA18,0,kS39,0,kA2,0,kA3,0,kA8,0,kA4,0,kA9,0,kA10,0,kA22,{};",
        r, g, b, (seed % 10) + 1, (seed % 8) + 1, platFlag
    );

    int count = 14 + (diff * 4);
    int x = 360;
    for (int i = 0; i < count; ++i) {
        int pat = (seed + i) % 4;
        if (platformer) {
            data += fmt::format("1,1,2,{},3,15;1,1,2,{},3,45;", x, x + 60);
            if (pat == 1 || diff >= 5) data += fmt::format("1,8,2,{},3,75;", x + 60);
            if (pat == 2) data += fmt::format("1,1,2,{},3,105;", x + 150);
            x += 240;
        } else {
            if (pat == 0) {
                data += fmt::format("1,8,2,{},3,15;", x);
                if (diff >= 5) data += fmt::format("1,8,2,{},3,15;", x + 30);
                if (diff == 6) data += fmt::format("1,8,2,{},3,15;", x + 60);
            } else if (pat == 1) {
                data += fmt::format("1,1,2,{},3,15;1,1,2,{},3,45;", x, x + 90);
            } else if (pat == 2) {
                data += fmt::format("1,35,2,{},3,15;1,8,2,{},3,15;", x, x + 60);
            } else {
                data += fmt::format("1,36,2,{},3,75;1,8,2,{},3,15;", x, x + 30);
            }
            x += (diff >= 5) ? 260 : 300;
        }
    }
    return data;
}

GJGameLevel* createCustomPlayableLevel(int modeType, int idx) {
    bool isEn = Mod::get()->getSettingValue<std::string>("idioma") == "en";
    auto level = GJGameLevel::create();
    level->m_levelType = GJLevelType::Saved;

    int diff = 3;

