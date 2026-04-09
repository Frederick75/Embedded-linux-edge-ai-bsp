#include <gst/gst.h>
#include <gst/rtsp-server/rtsp-server.h>
#include <string>
#include "edge/cli.hpp"
#include "edge/log.hpp"
int main(int argc, char** argv){
    gst_init(&argc, &argv);
    edge::CliArgs args(argc, argv);
    std::string device=args.get("--device","/dev/video0"), mount=args.get("--mount","/live"), port=args.get("--port","8554");
    std::string launch="( v4l2src device="+device+" ! video/x-raw,width=1280,height=720,framerate=30/1 ! videoconvert ! x264enc tune=zerolatency speed-preset=ultrafast bitrate=2048 ! h264parse ! rtph264pay name=pay0 pt=96 )";
    GstRTSPServer* server = gst_rtsp_server_new();
    gst_rtsp_server_set_service(server, port.c_str());
    GstRTSPMountPoints* mounts = gst_rtsp_server_get_mount_points(server);
    GstRTSPMediaFactory* factory = gst_rtsp_media_factory_new();
    gst_rtsp_media_factory_set_shared(factory, TRUE);
    gst_rtsp_media_factory_set_launch(factory, launch.c_str());
    gst_rtsp_mount_points_add_factory(mounts, mount.c_str(), factory);
    g_object_unref(mounts);
    if(gst_rtsp_server_attach(server, nullptr)==0){ edge::err("attach failed"); return 1; }
    edge::info("RTSP ready at rtsp://0.0.0.0:"+port+mount);
    GMainLoop* loop = g_main_loop_new(nullptr, FALSE); g_main_loop_run(loop);
    g_main_loop_unref(loop); g_object_unref(server); return 0;
}
