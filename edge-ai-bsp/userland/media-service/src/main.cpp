#include <gst/gst.h>
#include <string>
#include "edge/cli.hpp"
#include "edge/log.hpp"
int main(int argc, char** argv){
    gst_init(&argc,&argv);
    edge::CliArgs args(argc, argv);
    std::string device = args.get("--device", "/dev/video0");
    std::string launch = args.has("--probe")
        ? "v4l2src device="+device+" num-buffers=1 ! fakesink"
        : "v4l2src device="+device+" ! videoconvert ! autovideosink";
    GError* err=nullptr;
    GstElement* pipeline = gst_parse_launch(launch.c_str(), &err);
    if(!pipeline){ edge::err(err?err->message:"failed to create pipeline"); return 1; }
    edge::info("pipeline: " + launch);
    gst_element_set_state(pipeline, GST_STATE_PLAYING);
    gst_element_get_state(pipeline, nullptr, nullptr, 5*GST_SECOND);
    if(args.has("--probe")) { edge::info("probe ok"); gst_element_set_state(pipeline, GST_STATE_NULL); gst_object_unref(pipeline); return 0; }
    GMainLoop* loop = g_main_loop_new(nullptr, FALSE);
    g_main_loop_run(loop);
    gst_element_set_state(pipeline, GST_STATE_NULL); g_main_loop_unref(loop); gst_object_unref(pipeline); return 0;
}
