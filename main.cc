#include <drogon/HttpTypes.h>
#include <drogon/drogon.h>
#include <fstream>
#include <iostream>
#include <json/json.h>
#include <string>

bool parce_json_file(Json::Value *root, const char *path);

std::string create_svg() {
  std::ifstream file("../frontend/test.svg");
  std::stringstream buff;
  std::string langs[] = {"C", "cpp", "Assembly"};
  buff << file.rdbuf();
  Json::Value json;
  bool parced = parce_json_file(&json, "../frontend/colors.json");
  std::string svg = buff.str();
  if (parced) {
    std::cout << json["C"].asString() << "\n";
    std::cout << json.isMember("TTTT") << "\n";
  } else {
    std::cerr << "parsing failed";
  }
  size_t pos = svg.find("{languages_color}");
  if (pos != std::string::npos) {
    std::string s;
    float width = 147.19;
    float x = 0;
    for (auto lang : langs) {
      s += "<rect mask=\"url(#rect-mask)\" data-testid=\"lang-progress\" "
           "x=\"" +
           std::to_string(x) + "\"y=\"0\"width=\"" + std::to_string(width) +
           "\"height=\"8\"fill=\"" + json[lang].asString() + "\"/>";
      x += width;
    }
    svg.replace(pos, 18, s);
  }
  pos = svg.find("{lang-text}");
  if (pos != std::string::npos) {
    std::string s;
    float tran_y = 0;
    float x = 0;
    for (auto lang : langs) {
      s += "<g transform=\"translate(0," + std::to_string(tran_y) +
           ")\">"
           "<g class=\"stagger\" style=\"animation-delay: 450ms\">"
           "<circle cx=\"5\" cy=\"6\" r=\"5\" fill=\"#555555\" /> "
           "<text data-testid=\"lang-name\" x=\"15\" y=\"10\" "
           "class=\"lang-name\"> C 26.76 % </text> </g> </g> ";
      tran_y += 25;
    }
    svg.replace(pos, 12, s);
  }
  file.close();
  return svg;
}

using Callback = std::function<void(const drogon::HttpResponsePtr &)>;
int main() {

  drogon::app().registerHandler(
      "/lang", [&](const drogon::HttpRequestPtr &req, Callback &&callback) {
        int width = 600, height = 190;
        auto resp = drogon::HttpResponse::newHttpResponse();
        // resp->setContentTypeCode(drogon::CT_IMAGE_PNG);
        resp->setBody(create_svg());
        // std::cout << resp->body() << "\n";
        std::cout << "new image\n";
        callback(resp);
      });
  // Set HTTP listener address and port
  drogon::app().addListener("0.0.0.0", 8080);
  // Load config file
  drogon::app().loadConfigFile("../config.json");
  // Run HTTP framework,the method will block in the internal event loop
  drogon::app().run();
}

bool parce_json_file(Json::Value *root, const char *path) {
  std::ifstream file(path);

  if (!file.is_open()) {
    std::cerr << "Error opening file test.json" << std::endl;
    return false;
  }

  // Modern way to parse using CharReaderBuilder with streams (since JsonCpp
  // 0.10.0)
  Json::CharReaderBuilder builder;
  builder["collectComments"] =
      false; // Set to true if you want to keep comments
  JSONCPP_STRING errs;

  bool ok = Json::parseFromStream(builder, file, root, &errs);
  file.close(); // Close the file after parsing

  return ok;
}