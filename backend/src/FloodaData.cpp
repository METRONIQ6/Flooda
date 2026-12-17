#include "FloodaData.hpp"

namespace flooda::data {

std::string phaseToString(FloodPhase phase) {
    switch (phase) {
        case FloodPhase::Before: return "BEFORE FLOOD (Preparedness)";
        case FloodPhase::During: return "DURING FLOOD (Response & Survival)";
        case FloodPhase::After:  return "AFTER FLOOD (Recovery & Hygiene)";
    }
    return "UNKNOWN";
}

std::vector<SafetyTip> createDefaultSafetyTips() {
    return {
        // BEFORE FLOOD
        {
            1, FloodPhase::Before, "Emergency Kit",
            "Assemble a 72-Hour Go-Bag",
            "Pack drinking water (3L per person/day), dry rations, flashlight, extra batteries, first-aid kit, prescription medicines, whistle, and power bank in a waterproof backpack.",
            "Keep a zipped 30L backpack near the main door with ORS packets, paracetamol, dry biscuits, a 10,000mAh power bank, and a loud whistle for rescue signaling."
        },
        {
            2, FloodPhase::Before, "Documents",
            "Waterproof Important Documents",
            "Seal Aadhaar card, ration card, bank passbook, land records, and medical prescriptions inside zip-lock pouches and keep scanned copies on cloud/phone.",
            "Place laminated family IDs inside two nested zip-lock bags at the top of your Go-Bag so they stay dry even during waist-deep evacuation."
        },
        {
            3, FloodPhase::Before, "Home Safety",
            "Elevate Utilities & Drain Paths",
            "Clear roof gutters, storm drains, and compound outlets before monsoon. Move electrical appliances, LPG cylinders, and chemicals above expected flood levels.",
            "Place your refrigerator and inverter on 18-inch concrete blocks or wooden platforms, and clear plastic waste from street-side storm grates."
        },
        {
            4, FloodPhase::Before, "Planning",
            "Map Evacuation Routes & Safe Shelters",
            "Identify the nearest high-ground relief camp, two alternative exit routes, and a family meeting point in case mobile networks fail.",
            "Mark your nearest government school relief center on an offline map app and agree that all family members meet there if separated."
        },
        {
            5, FloodPhase::Before, "Alerts",
            "Monitor IMD & CWC Flood Warnings",
            "Follow India Meteorological Department (IMD) red/orange alerts, Central Water Commission (CWC) river bulletins, and SACHET disaster alert SMS broadcasts.",
            "Enable emergency cell-broadcast alerts on your phone and check local district collectorate updates whenever heavy rainfall exceeds 100mm in 24 hours."
        },

        // DURING FLOOD
        {
            6, FloodPhase::During, "Utilities",
            "Shut Off Main Electricity & Gas",
            "If floodwater begins entering your home or you are ordered to evacuate, turn off the main circuit breaker (MCB) and close the LPG cylinder regulator immediately.",
            "Before stepping onto a wet floor, use dry rubber-soled footwear and flip the main MCB switch down; never touch switches while standing in water."
        },
        {
            7, FloodPhase::During, "Evacuation",
            "Never Walk or Drive Through Moving Water",
            "Just 15 cm (6 inches) of fast-moving water can knock an adult down, and 30-60 cm can sweep away a car or SUV. Turn around, don't drown.",
            "If a submerged road hides open manholes or broken curbs, take higher detour routes or wait at a safe elevated building rather than crossing."
        },
        {
            8, FloodPhase::During, "Evacuation",
            "Move to Higher Ground Early",
            "Evacuate immediately when authorities issue an alert instead of waiting for water to rise. Carry only your Go-Bag, elders, children, and pets.",
            "When river bund warnings sound, move to the upper floor or designated relief camp while roads are still passable instead of waiting until midnight."
        },
        {
            9, FloodPhase::During, "Electrical Hazard",
            "Stay Away from Downed Power Lines",
            "Floodwater conducts electricity. Keep at least 10 meters away from fallen poles, submerged transformers, and sparking junction boxes.",
            "If you see a fallen electric wire in street water, warn neighbors, block the approach safely, and call 112 or the local electricity board."
        },
        {
            10, FloodPhase::During, "Signaling",
            "Signal Rescue Teams Safely",
            "If trapped indoors by rising water, move to the roof or highest floor—never an enclosed attic. Use bright cloth, flashlight, or whistle to attract NDRF/SDRF.",
            "Tie a bright orange or white cloth to a stick on your terrace and blow your whistle in three short bursts whenever a rescue boat or helicopter passes."
        },

        // AFTER FLOOD
        {
            11, FloodPhase::After, "Structural Safety",
            "Wait for Official All-Clear Before Returning",
            "Do not re-enter flooded buildings until authorities declare the area safe. Check for wall cracks, tilted pillars, and sagging ceilings first.",
            "Inspect outer walls and staircases in daylight using a flashlight before bringing family members back inside a ground-floor home."
        },
        {
            12, FloodPhase::After, "Health & Water",
            "Boil Water & Discard Contaminated Food",
            "Floodwater carries sewage and bacteria. Drink only boiled (at least 1 minute rolling boil) or sealed/chlorinated water, and throw out food touched by floodwater.",
            "Use chlorine tablets or boil tap water before drinking or brushing teeth for at least a week after floodwaters recede."
        },
        {
            13, FloodPhase::After, "Electrical Check",
            "Get Electrical Wiring Inspected",
            "Never turn the main MCB back on if sockets, meters, or appliances were submerged. Have a licensed electrician dry and test the system first.",
            "Wait until an electrician checks insulation resistance of wet wall sockets and dries motors before restoring power."
        },
        {
            14, FloodPhase::After, "Wildlife & Pests",
            "Watch for Snakes, Insects & Stagnant Water",
            "Snakes and rodents seek dry shelter inside homes and debris after floods. Drain stagnant water around your house to prevent dengue and leptospirosis.",
            "Wear thick boots and gloves while clearing mud, use a stick to poke piles of debris first, and apply disinfectant to floors."
        },
        {
            15, FloodPhase::After, "Documentation",
            "Photograph Damage & Report Relief Claims",
            "Take clear photos of property, crop, or vehicle damage before cleaning up, and contact local revenue/municipal offices for disaster relief.",
            "Capture timestamped photos of watermarks on walls and damaged appliances before washing away silt for insurance and relief verification."
        }
    };
}

std::vector<ChecklistItem> createDefaultChecklist() {
    return {
        { 1,  "Emergency Kit",   "Store 3-day drinking water supply (3L per person/day)", "HIGH",   false },
        { 2,  "Emergency Kit",   "Pack dry/non-perishable food & infant/elderly nutrition", "HIGH",   false },
        { 3,  "Emergency Kit",   "Prepare first-aid kit, ORS packets & 7-day medicines",    "HIGH",   false },
        { 4,  "Emergency Kit",   "Keep waterproof flashlight, extra batteries & whistle",   "HIGH",   false },
        { 5,  "Power & Comms",   "Fully charge 10,000mAh+ power bank & backup phone",       "HIGH",   false },
        { 6,  "Power & Comms",   "Save Indian emergency numbers (112, 1078, 1070, 108)",    "HIGH",   false },
        { 7,  "Documents",       "Seal IDs, bank & medical records in waterproof pouches",  "HIGH",   false },
        { 8,  "Documents",       "Back up scanned documents to cloud / offline USB",        "MEDIUM", false },
        { 9,  "Home Prep",       "Clean roof gutters, courtyard & street storm drains",     "MEDIUM", false },
        { 10, "Home Prep",       "Elevate inverter, appliances & chemicals above flood line","HIGH",  false },
        { 11, "Home Prep",       "Know exact location of main MCB & LPG shut-off valve",    "HIGH",   false },
        { 12, "Evacuation Plan", "Identify 2 safe routes & nearest relief camp",            "HIGH",   false },
        { 13, "Evacuation Plan", "Keep cash in small denominations in Go-Bag",              "MEDIUM", false },
        { 14, "Evacuation Plan", "Prepare sturdy shoes, raincoat & spare dry clothes",      "MEDIUM", false },
        { 15, "Recovery",        "Stock disinfectant, rubber gloves & chlorine tablets",    "MEDIUM", false }
    };
}

std::vector<EmergencyContact> createIndianEmergencyContacts() {
    return {
        { "National Emergency Response (ERSS)", "112",  "All India", "Any life-threatening emergency (Police, Fire, Rescue)" },
        { "NDRF Helpline (Disaster Rescue)",    "1078", "All India", "Flood rescue, trapped persons, NDRF team deployment" },
        { "State Disaster Management (SDMA)",   "1070", "State-wide", "State flood control room & relief camp info" },
        { "District Emergency Operation Ctr",   "1077", "District",   "Local flood alerts, evacuation & shelter support" },
        { "Ambulance / Medical Emergency",      "108",  "All India", "Medical emergencies, injuries, waterborne illness" },
        { "Fire & Rescue Services",             "101",  "All India", "Electrical fires, building collapse, rescue" },
        { "Police Control Room",                "100",  "All India", "Law & order, missing persons, road closures" },
        { "Women Helpline",                     "1091", "All India", "Women safety during shelter/evacuation" },
        { "Childline India",                    "1098", "All India", "Lost or distressed children during disasters" },
        { "Drinking Water / Jal Board Support", "1916", "Regional",  "Contaminated water supply or pipeline damage" }
    };
}

std::vector<QuizQuestion> createFloodQuizQuestions() {
    return {
        {
            1,
            "What is the single all-in-one National Emergency Helpline number in India?",
            { "100", "112", "1098", "1916" },
            1,
            "112 is India's unified Emergency Response Support System (ERSS) number for Police, Fire, and Rescue."
        },
        {
            2,
            "How much fast-moving floodwater can knock an adult off their feet?",
            { "15 cm (6 inches)", "90 cm (3 feet)", "150 cm (5 feet)", "Only chest-deep water" },
            0,
            "Just 15 cm (6 inches) of fast-flowing water can sweep an adult off their feet."
        },
        {
            3,
            "What should you do FIRST before evacuating if floodwater begins entering your home?",
            { "Turn on all lights to see clearly", "Switch off the main MCB & LPG regulator", "Open all ground-floor windows", "Use the elevator" },
            1,
            "Switching off the main electrical breaker (MCB) and closing the LPG regulator prevents electrocution and gas leaks."
        },
        {
            4,
            "Which number connects to the NDRF (National Disaster Response Force) helpline?",
            { "1078", "101", "104", "181" },
            0,
            "1078 is the dedicated NDRF helpline for disaster rescue and flood emergencies in India."
        },
        {
            5,
            "Where should you move if floodwater traps you inside a multi-story building?",
            { "Basement", "Closed attic with no exit", "Rooftop or highest open floor", "Garage" },
            2,
            "Move to the highest open floor or rooftop so rescue teams can spot and reach you."
        },
        {
            6,
            "What is the recommended minimum drinking water reserve per person per day in a 72-hour Go-Bag?",
            { "0.5 Liters", "1 Liter", "3 Liters", "10 Liters" },
            2,
            "Disaster agencies recommend at least 3 liters of clean drinking water per person per day."
        },
        {
            7,
            "If you encounter a flooded road while driving, what is the safest action?",
            { "Drive faster to cross quickly", "Turn around and find an alternate route", "Follow a heavy truck closely", "Switch off headlights and drive" },
            1,
            "30-60 cm of moving water can sweep away vehicles, and flooded roads hide washed-out pavement or open manholes."
        },
        {
            8,
            "After floodwaters recede, what should you do before switching the house electricity back on?",
            { "Wait 10 minutes and flip the MCB", "Have a licensed electrician inspect wet wiring", "Plug in a fan to dry sockets", "Test with a metal rod" },
            1,
            "Submerged wiring and outlets can cause short circuits or electrocution; always get an electrician's clearance."
        },
        {
            9,
            "Which disease risk increases due to stagnant floodwater and contaminated drinking water?",
            { "Dengue & Leptospirosis", "Asthma only", "Sunburn", "Vitamin D deficiency" },
            0,
            "Stagnant water breeds mosquitoes (dengue/malaria), and floodwater spreads bacterial infections like leptospirosis and cholera."
        },
        {
            10,
            "Which Indian emergency number reaches the District Emergency Operation Center?",
            { "1077", "1091", "102", "139" },
            0,
            "1077 connects to the District Emergency Operation Center (DEOC) while 1070 connects to the State (SDMA) control room."
        }
    };
}

} // namespace flooda::data
