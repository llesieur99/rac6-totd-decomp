/* Fields read by the two axes of the follow camera. Names describe
 * observed use. The omitted fields and original types are unknown.
 */
#ifndef FOLLOW_CAMERA_H
#define FOLLOW_CAMERA_H

struct FollowSettings {
    char pad[0x114a8];
    int invert_yaw;
    int invert_pitch;
    float speed;
};

struct FollowCamera {
    char pad[0x138];
    float pitch;
    char gap[8];
    float sensitivity;
};

struct FollowMode {
    char pad[0x5c];
    float pitch;
    char gap[0x1b];
    unsigned char enabled;
};

extern struct FollowSettings g_101EFB20;
extern float g_1006036C[2];

#endif
