#version 330
uniform mat4 mMV;
uniform mat4 mProj;

in vec3 vPos;

void main()
{
	gl_Position = mProj * mMV * vec4(vPos, 1.0);
}