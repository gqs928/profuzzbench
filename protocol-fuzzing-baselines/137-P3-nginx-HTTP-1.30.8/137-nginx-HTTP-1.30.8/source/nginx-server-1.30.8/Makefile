
default:	build

clean:
	rm -rf Makefile objs

.PHONY:	default clean

build:
	$(MAKE) -f objs/Makefile

install:
	$(MAKE) -f objs/Makefile install

modules:
	$(MAKE) -f objs/Makefile modules

upgrade:
	/home/kali/Documents/ChatGPT/模糊测试/deliverables/12-protocol-baselines-2026-11-03-framework/137-nginx-HTTP-1.30.8/source/nginx-server-1.30.8/../server-install/sbin/nginx -t

	kill -USR2 `cat /home/kali/Documents/ChatGPT/模糊测试/deliverables/12-protocol-baselines-2026-11-03-framework/137-nginx-HTTP-1.30.8/source/nginx-server-1.30.8/../server-runtime/nginx.pid`
	sleep 1
	test -f /home/kali/Documents/ChatGPT/模糊测试/deliverables/12-protocol-baselines-2026-11-03-framework/137-nginx-HTTP-1.30.8/source/nginx-server-1.30.8/../server-runtime/nginx.pid.oldbin

	kill -QUIT `cat /home/kali/Documents/ChatGPT/模糊测试/deliverables/12-protocol-baselines-2026-11-03-framework/137-nginx-HTTP-1.30.8/source/nginx-server-1.30.8/../server-runtime/nginx.pid.oldbin`

.PHONY:	build install modules upgrade
