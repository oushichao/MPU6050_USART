import serial
import struct
current_statu=0
frame_buf=[]
check_data=0x0C
def data_test(data):
    global current_statu
    global check_data
    global frame_buf
    if current_statu==0 and data==0xAA:
        current_statu=1
    elif(current_statu==1 and data==0x55):
        current_statu=2
    elif(current_statu==2 and data==0x0C):
        current_statu=3
    elif(current_statu==3):
        frame_buf.append(data)
        check_data+=data
        if len(frame_buf)>=12:
            current_statu=4
            check_data&=0xFF
    elif(current_statu==4 and data==check_data):
        current_statu=5
    elif(current_statu==5 and data==0xFE):
        ax,ay,az,gx,gy,gz=struct.unpack('>6h',bytes(frame_buf))
        print("AX:",ax,end=' ')
        print("AY:",ay,end=' ')
        print("AZ:",az,end=' ')
        print("GX:",gx,end=' ')
        print("GY:",gy,end=' ')
        print("GZ:",gz)
        current_statu=0
        frame_buf=[]
        check_data=0x0C
    else:
        current_statu=0
        frame_buf=[]
        check_data=0x0C

try:
    ser=serial.Serial("COM11",115200,timeout=0.01)
    while(True):
        data=ser.read(1)
        if data:
            data_int=data[0]
            data_test(data_int)
except KeyboardInterrupt:
    print("\n用户终止程序")
finally:
    if 'ser' in locals():
        ser.close()
    print("串口已关闭")

