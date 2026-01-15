#include <iostream>
#include <vector>
#include <array>
#include <list>
#include <string>
#include <algorithm>
#include <random>
#include <numeric>

enum ToneAxis {HARSH, ELEGANT, WHIMSICAL};

struct Settings
{
	ToneAxis tone;
	float toneStrength;
};

struct LexEntry
{
	std::string text;
	float harsh;
	float elegant;
	float whimsical;
};


size_t weightedChoice(const std::vector<float>& weights, std::mt19937& rng)
{
	if (weights.empty()) return 0;

	float total = 0.0f;
	for (float w : weights)
		total += std::max(0.0f, w);

	if (total <= 0.0f)
	{
		std::uniform_int_distribution<size_t> uni(0, weights.size() - 1);
		return uni(rng);
	}

	std::uniform_real_distribution<float> dist(0.0f, total);
	float r = dist(rng);
	
	float acc = 0.0f;
	for (int i = 0; i < weights.size(); i++) 
	{
		acc += std::max(0.0f, weights[i]);
		if (r <= acc) return i;
	}
	return weights.size() - 1;
}


float computeWeight(const LexEntry& entry,
	float userHarsh,
	float userElegant,
	float userWhimsical)
{
	return userHarsh * entry.harsh
		+ userElegant * entry.elegant
		+ userWhimsical * entry.whimsical;
}


std::vector<float> buildWeights(const std::vector<LexEntry>& list,
	float userHarsh, float userElegant, float userWhimsical)
{
	std::vector<float> weights;
	weights.reserve(list.size());

	for (const LexEntry& e : list)
	{
		weights.push_back(computeWeight(e, userHarsh, userElegant, userWhimsical));
	}
	return weights;
}


std::string generateName(const std::vector<LexEntry>& pre, std::vector<LexEntry>& mid, std::vector<LexEntry>& suf, float userHarsh, float userElegant, float userWhimsical, std::mt19937& rng)
{
	std::vector<float> preWeights = buildWeights(pre, userHarsh, userElegant, userWhimsical);
	std::vector<float> midWeights = buildWeights(mid, userHarsh, userElegant, userWhimsical);
	std::vector<float> sufWeights = buildWeights(suf, userHarsh, userElegant, userWhimsical);

	size_t preIndex = weightedChoice(preWeights, rng);
	size_t midIndex = weightedChoice(midWeights, rng);
	size_t sufIndex = weightedChoice(sufWeights, rng);

	std::string name = pre[preIndex].text;
	name += mid[midIndex].text;
	name += suf[sufIndex].text;

	return name;

}


void initializeLexicon(std::vector<LexEntry>& pre, std::vector<LexEntry>& mid, std::vector<LexEntry>& suf) 
{
	// Prefix, Harsh, Elegant, Whimiscal
	pre.push_back({ "Krag", 0.9, 0.1, 0.2 });
	pre.push_back({ "Oakh", 0.7, 0.4, 0.2 });
	pre.push_back({ "Aethel", 0.1, 0.9, 0.3 });
	pre.push_back({ "Lumi", 0.1, 0.7, 0.8 });
	pre.push_back({ "Zar", 0.8, 0.3, 0.4 });
	pre.push_back({ "Boffin", 0.2, 0.1, 0.9 });

	// Middle, Harsh, Elegant, Whimiscal
	mid.push_back({ "varg", 0.9, 0.2, 0.1 });
	mid.push_back({ "en", 0.4, 0.6, 0.4 });
	mid.push_back({ "alis", 0.1, 0.9, 0.3 });
	mid.push_back({ "piddle", 0.2, 0.1, 0.9 });
	mid.push_back({ "o", 0.5, 0.5, 0.5 });

	// Suffix, Harsh, Elegant, Whimiscal
	suf.push_back({ "ghast", 0.9, 0.1, 0.1 });
	suf.push_back({ "thax", 0.8, 0.3, 0.4 });
	suf.push_back({ "del", 0.2, 0.8, 0.5 });
	suf.push_back({ "tide", 0.3, 0.7, 0.4 });
	suf.push_back({ "wink", 0.1, 0.2, 0.9 });
	suf.push_back({ "shire", 0.2, 0.6, 0.7 });

}


int main()
{
	std::vector<LexEntry> pre;
	std::vector<LexEntry> mid;
	std::vector<LexEntry> suf;

	initializeLexicon(pre, mid, suf);

	std::random_device rd;
	std::mt19937 rng(rd());

	float userHarsh = 0.0f, userElegant = 0.0f, userWhimsical = 0.0f;
	int nameCount = 0;

	std::cout << "Enter Harsh (0..1 or 0..100): ";
	std::cin >> userHarsh;

	std::cout << "Enter Elegant (0..1 or 0..100): ";
	std::cin >> userElegant;

	std::cout << "Enter Whimsical (0..1 or 0..100): ";
	std::cin >> userWhimsical;

	std::cout << "How many names to generate? ";
	std::cin >> nameCount;

	for (int i = 0; i < nameCount; ++i)
	{
		std::cout << generateName(pre, mid, suf, userHarsh, userElegant, userWhimsical, rng) << "\n";
	}

	return 0;
}
