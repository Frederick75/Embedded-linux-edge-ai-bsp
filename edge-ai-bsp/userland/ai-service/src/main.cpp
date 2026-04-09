#include <gst/app/gstappsink.h>
#include <gst/gst.h>
#include <iomanip>
#include <iostream>
#include <sstream>
#include <string>
#include <vector>
#include "edge/cli.hpp"
#include "edge/log.hpp"
#include "../include/mock_infer.hpp"
#if defined(EDGE_ENABLE_TFLITE)
#include <tensorflow/lite/interpreter.h>
#include <tensorflow/lite/kernels/register.h>
#include <tensorflow/lite/model.h>
#endif
struct App { std::string device="/dev/video0"; std::string model; int width=640; int height=480; int fps=5; MockInfer mock;
#if defined(EDGE_ENABLE_TFLITE)
std::unique_ptr<tflite::FlatBufferModel> tflite_model; std::unique_ptr<tflite::Interpreter> interpreter;
#endif
};
static std::string to_json(const std::vector<Detection>& ds){
    std::ostringstream oss; oss << "{\"detections\":[";
    for(size_t i=0;i<ds.size();++i){ auto& d=ds[i]; if(i) oss << ","; oss << "{\"label\":\""<<d.label<<"\",\"score\":"<<std::fixed<<std::setprecision(2)<<d.score<<",\"x\":"<<d.x<<",\"y\":"<<d.y<<",\"w\":"<<d.w<<",\"h\":"<<d.h<<"}"; }
    oss << "]}"; return oss.str();
}
static GstFlowReturn on_sample(GstAppSink* sink, gpointer user_data){
    auto* app = static_cast<App*>(user_data);
    GstSample* sample = gst_app_sink_pull_sample(sink); if(!sample) return GST_FLOW_ERROR;
    GstBuffer* buffer = gst_sample_get_buffer(sample); GstMapInfo map{};
    if(gst_buffer_map(buffer, &map, GST_MAP_READ)){ auto ds = app->mock.run(map.data, map.size, app->width, app->height); std::cout << to_json(ds) << std::endl; gst_buffer_unmap(buffer, &map); }
    gst_sample_unref(sample); return GST_FLOW_OK;
}
int main(int argc, char** argv){
    gst_init(&argc,&argv); edge::CliArgs args(argc, argv); App app;
    app.device=args.get("--device","/dev/video0"); app.model=args.get("--model",""); app.width=std::stoi(args.get("--width","640")); app.height=std::stoi(args.get("--height","480")); app.fps=std::stoi(args.get("--fps","5"));
    app.mock.load(app.model);
    std::string launch="v4l2src device="+app.device+" ! video/x-raw,width="+std::to_string(app.width)+",height="+std::to_string(app.height)+",framerate="+std::to_string(app.fps)+"/1 ! videoconvert ! appsink name=sink emit-signals=true sync=false max-buffers=2 drop=true";
    GError* err=nullptr; GstElement* pipeline=gst_parse_launch(launch.c_str(), &err); if(!pipeline){ edge::err(err?err->message:"pipeline create failed"); return 1; }
    GstElement* sink = gst_bin_get_by_name(GST_BIN(pipeline), "sink"); if(!sink){ edge::err("appsink missing"); return 1; }
    g_signal_connect(sink, "new-sample", G_CALLBACK(on_sample), &app); gst_object_unref(sink);
    gst_element_set_state(pipeline, GST_STATE_PLAYING); edge::info("AI service running");
    GMainLoop* loop=g_main_loop_new(nullptr, FALSE); g_main_loop_run(loop);
    gst_element_set_state(pipeline, GST_STATE_NULL); g_main_loop_unref(loop); gst_object_unref(pipeline); return 0;
}
