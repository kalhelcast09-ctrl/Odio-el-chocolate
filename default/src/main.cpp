#include <Geode/Geode.hpp>
#include <Geode/modify/MenuLayer.hpp>
#include <Geode/modify/GameLevelManager.hpp>
#include <Geode/modify/PlayerObject.hpp>
#include <Geode/modify/PlayLayer.hpp>
#include <Geode/modify/GameManager.hpp>
#include <vector>

using namespace geode::prelude;

static int g_activeCustomMode = 0;

std::string getLevelTitle(int globalIdx, bool isEn) {
    static const char* classicEs[] = {
        "Cacao Cero", "Alergia Dulce", "Fresa Suprema", "Cero Azucar", "Rechazo Total",
        "Vainilla Pura", "Sabor Prohibido", "Rant Inicial", "Sin Calorias", "Menta Acida",
        "El Gato de Fresa", "Ridiculos Infantiles", "Ya Soy Grande", "Basta de Dulces", "Limon Explosivo",
        "Fabrica Destruida", "Cosas de Chicas Grandes", "Tornado de Frutas", "Amargura Pura", "Caramelo Quemado",
        "Alerta de Cacao", "Escudo Anti-Dulce", "Me Tienen Cansada", "Parecen Bebes", "Turbo Fresa",
        "Galleta Rota", "Nube Acida", "Furia Rosada", "Colapso de Azucar", "Invasion Frutal",
        "Zona Libre de Cacao", "El Juicio de Mely", "Sinfonia Amarga", "Odio el Chocolate"
    };
    static const char* classicEn[] = {
        "Zero Cacao", "Sweet Allergy", "Supreme Strawberry", "Zero Sugar", "Total Rejection",
        "Pure Vanilla", "Forbidden Flavor", "Initial Rant", "No Calories", "Sour Mint",
        "The Strawberry Cat", "Childish Ridiculous", "I'm Grown Up Now", "Enough Sweets", "Explosive Lemon",
        "Destroyed Factory", "Grown Girl Stuff", "Fruit Tornado", "Pure Bitterness", "Burnt Caramel",
        "Cacao Alert", "Anti-Sweet Shield", "I'm Tired of You All", "You Act Like Babies", "Turbo Strawberry",
        "Broken Cookie", "Sour Cloud", "Pink Fury", "Sugar Collapse", "Fruit Invasion",
        "Cacao-Free Zone", "Mely's Judgment", "Bitter Symphony", "I Hate Chocolate"
    };
    static const char* galaxyEs[] = {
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
    static const char* galaxyEn[] = {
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
    static const char* fortEs[] = {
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
    static const char* fortEn[] = {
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

    if (globalIdx < 34) return isEn ? classicEn[globalIdx] : classicEs[globalIdx];
    if (globalIdx < 94) return isEn ? galaxyEn[globalIdx - 34] : galaxyEs[globalIdx - 34];
    return isEn ? fortEn[globalIdx - 94] : fortEs[globalIdx - 94];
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

GJGameLevel* buildLevelByIndex(int globalIdx) {
    bool isEn = Mod::get()->getSettingValue<std::string>("idioma") == "en";
    auto level = GJGameLevel::create();
    level->m_levelType = GJLevelType::Saved;
    level->m_levelName = getLevelTitle(globalIdx, isEn);
    level->m_levelID = 9000 + globalIdx;

    bool platformer = (globalIdx >= 94);
    int localIdx = (globalIdx < 34) ? globalIdx : (globalIdx < 94 ? globalIdx - 34 : globalIdx - 94);

    bool isDemon = false;
    int demonDiff = 3;
    if (globalIdx < 34) {
        isDemon = (localIdx == 11 || localIdx == 18 || localIdx == 23 || localIdx == 28 || localIdx == 31 || localIdx == 33);
        if (localIdx == 33) demonDiff = 6;
        else if (localIdx == 31) demonDiff = 5;
        else if (localIdx == 28) demonDiff = 0;
        else if (localIdx >= 18) demonDiff = 4;
    } else if (globalIdx < 94) {
