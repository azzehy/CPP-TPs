#include "Analysis.h"
#include "ImageFilter.h"
#include "ImagePipeline.h"
#include "PixelBuffer.h"
#include <iostream>
#include <string>
#include <vector>

using namespace std;

int main()
{
	//Q14
	PixelBuffer image1(4);
	image1[0] = 10;
	image1[1] = 50;
	image1[2] = 100;
	image1[3] = 200;
	PixelBuffer image2(3, 230);

	cout << "image 1 : " << image1 << endl;
	cout << "image 2 : " << image2 << endl;

	ImagePipeline pipeline;
	pipeline.addFilter(new BrightnessFilter(20));
	pipeline.addFilter(new InvertFilter());

	vector<PixelBuffer> results;
	results.push_back(pipeline.process(image1));
	results.push_back(pipeline.process(image2));
	cout << "image 1 filtree : " << results[0] << endl;
	cout << "image 2 filtree : " << results[1] << endl;

	cout << "images sombres :";
	for (size_t index : selectMatching(results, DarkDetector(50)))
		cout << " " << index;
	cout << endl;

	cout << "images de plus de 3 pixels :";
	for (size_t index : selectMatching(results, [](const PixelBuffer& image) { return image.getSize() > 3; }))
		cout << " " << index;
	cout << endl;

	vector<int> a = { 1, 2, 3 };
	vector<double> b = { 0.5, 0.25, 1.5 };
	cout << "sommes :";
	for (double x : addVectors(a, b))
		cout << " " << x;
	cout << endl;

	//Q17
	cout << "filtres modifies : " << pipeline.changeAllOffsets(40) << endl;
	cout << "image 1 avec un filtre en erreur : " << pipeline.process(image1) << endl;

	cout << "journal d'erreurs : " << pipeline.getErrorLog().size() << endl;
	for (const string& message : pipeline.getErrorLog())
		cout << "- " << message << endl;

	return 0;
}
