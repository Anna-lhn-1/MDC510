#!/usr/bin/expect -f
# 在组件目录执行：优先传 bin/；若无 bin/，传与组件同名的可执行文件
# 不创建远端目录，若远端不存在会传输失败（按你的要求）

# ===== 配置 =====
set timeout 120
set SSH_USER "root"
set SSH_PASS "Huawei12#$"

set HOST_A "192.168.13.1"
set HOST_B "192.168.13.11"
set WS_A   "Adsfi_510_A"
set WS_B   "Adsfi_510_B"

# 发往 A 的组件名单；不在此列表的发往 B
set WHITE_A {Camera_Swc cameraswc  lidar_det lidar_det_base Imu_Swc camera_lane_base  camerasurroundswc  Camera_Surround_Swc lanes_det lidarswc Lidar_Swc   camera_det camera_det_base  Chassis_Swc chassisswc}

# ===== 当前组件 & 本地路径 =====
set script_dir [file dirname [file normalize $argv0]]
set comp_name  [file tail $script_dir]
set local_bin_dir  [file join $script_dir bin]
set local_single   [file join $script_dir $comp_name]

# ===== 目标主机选择 =====
proc is_in {name lst} { foreach x $lst { if {$x eq $name} { return 1 } } ; return 0 }
if {[is_in $comp_name $WHITE_A]} {
    set host $HOST_A
    set ws   $WS_A
} else {
    set host $HOST_B
    set ws   $WS_B
}
set remote_dir "/opt/usr/home/sshuser/$ws/gea/runtime_service/$comp_name/bin"

# ===== 判定传什么 =====
set mode ""
if {[file isdirectory $local_bin_dir]} {
    set mode "dir"
} elseif {[file exists $local_single]} {
    set mode "single"
}

if {$mode eq ""} {
    puts "ERROR: 未找到可传内容：既没有 $local_bin_dir，也没有 $local_single"
    exit 1
}

puts "组件: $comp_name"
puts "目标: $host:$remote_dir"
if {$mode eq "dir"} {
    puts "模式: 传 bin/ 目录"
    set cmd "scp -pr \"$local_bin_dir/.\" $SSH_USER@$host:\"$remote_dir/\""
} else {
    puts "模式: 传与组件同名的可执行文件 \"$comp_name\""
    set cmd "scp -p \"$local_single\" $SSH_USER@$host:\"$remote_dir/\""
}

# ===== 执行 scp（自动处理首连提示和密码） =====
spawn bash -lc $cmd
expect {
    -re "(?i)are you sure you want to continue connecting" {
        send -- "yes\r"
        exp_continue
    }
    -re "(?i)password:" {
        send -- "$SSH_PASS\r"
        exp_continue
    }
    eof
}

puts "OK: $comp_name 已同步到 $host:$remote_dir"
exit 0

